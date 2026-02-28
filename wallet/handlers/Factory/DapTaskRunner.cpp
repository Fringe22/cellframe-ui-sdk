#include "DapTaskRunner.h"
#include "DapWorkerFactory.h"
#include <DapLogCpp/DapLog.h>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <cassert>
#ifdef _WIN32
#include <windows.h>
#endif

#define LOG_TAG "DapTaskRunner"

DapTaskRunner::MainThreadPoster DapTaskRunner::s_poster;

namespace {

class ThreadPool
{
public:
    explicit ThreadPool(size_t count)
    {
        for(size_t i = 0; i < count; ++i)
        {
            m_workers.emplace_back([this]()
            {
                while(true)
                {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(m_mutex);
                        m_cv.wait(lock, [this]() { return m_stop || !m_tasks.empty(); });
                        if(m_stop && m_tasks.empty())
                        {
#ifdef _WIN32
                            // On MinGW, simultaneous thread exits cause a deadlock:
                            // worker ~_State_impl → free() (heap lock) vs
                            // DllMain DLL_THREAD_DETACH (loader lock).
                            // ExitThread skips _State_impl/CRT cleanup, preventing
                            // heap lock acquisition that causes circular dependency.
                            lock.unlock();
                            ExitThread(0);
#else
                            return;
#endif
                        }
                        task = std::move(m_tasks.front());
                        m_tasks.pop();
                    }
                    task();
                    {
                        std::lock_guard<std::mutex> lock(m_mutex);
                        ++m_completedCount;
                    }
                    m_doneCv.notify_all();
                }
            });
        }
    }

    ~ThreadPool()
    {
        shutdown(0);
    }

    void enqueue(std::function<void()> task)
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if(m_stop)
                return;
            m_tasks.push(std::move(task));
            ++m_enqueuedCount;
        }
        m_cv.notify_one();
    }

    // Clear pending tasks, signal stop, wait for running tasks up to timeoutMs
    void shutdown(int timeoutMs)
    {
        size_t dropped = 0;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if(m_stop)
                return;
            dropped = m_tasks.size();
            std::queue<std::function<void()>> empty;
            m_tasks.swap(empty);
            m_stop = true;
        }
        m_cv.notify_all();

        if(dropped > 0)
        {
            dapInfo() << "[ThreadPool] Dropped" << dropped << "pending tasks";
        }

        if(timeoutMs > 0)
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_doneCv.wait_for(lock, std::chrono::milliseconds(timeoutMs),
                [this]() { return m_completedCount >= m_enqueuedCount || m_tasks.empty(); });
        }

#ifdef _WIN32
        // Workers exit via ExitThread — no join/detach/new needed.
        // Any heap operation (malloc/free) would deadlock because
        // DllMain(DLL_THREAD_DETACH) under loader lock may need heap,
        // while worker threads doing free() hold heap lock waiting for loader.
        // Pool object is intentionally leaked (see pool()), so std::thread
        // destructors never fire and std::terminate is avoided.
#else
        for(auto& w : m_workers)
        {
            if(w.joinable())
                w.detach();
        }
        m_workers.clear();
#endif
    }

private:
    std::vector<std::thread> m_workers;
    std::queue<std::function<void()>> m_tasks;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::condition_variable m_doneCv;
    size_t m_enqueuedCount = 0;
    size_t m_completedCount = 0;
    bool m_stop = false;
};

ThreadPool& pool()
{
#ifdef _WIN32
    // Intentionally leaked: prevents ~ThreadPool → ~std::thread → std::terminate
    // for workers that exited via ExitThread (still appear "joinable").
    static ThreadPool* p = new ThreadPool(16);
    return *p;
#else
    static ThreadPool p(16);
    return p;
#endif
}

} // anonymous namespace

void DapTaskRunner::setMainThreadPoster(MainThreadPoster poster)
{
    s_poster = std::move(poster);
}

void DapTaskRunner::shutdown(int timeoutMs)
{
    dapInfo() << LOG_TAG << "Shutting down thread pool, timeout:" << timeoutMs << "ms";
    pool().shutdown(timeoutMs);
}

void DapTaskRunner::run(const std::string& className,
                        const DapJsonObject& params,
                        const OperationContext& opContext,
                        CommandExecution::IExecutionSession* session,
                        ResultCallback callback)
{
    assert(session && "Session is required");
    assert(!opContext.commandName.empty() && "opContext.commandName is required");
    assert(!opContext.sessionId.empty() && "opContext.sessionId is required");

    DapAbstractCommand* task = DapWorkerFactory::instance()->createWorker(className);

    if(!task)
    {
        dapWarning() << LOG_TAG << className << "not found in DapWorkerFactory";
        if(callback)
        {
            auto cb = std::move(callback);
            auto poster = s_poster;
            if(poster)
            {
                poster([cb]()
                {
                    cb(DapJsonValue(std::string("Invalid task name")));
                });
            }
            else
            {
                cb(DapJsonValue(std::string("Invalid task name")));
            }
        }
        return;
    }

    task->setSession(session);
    task->setOperationContext(opContext);

    auto taskPtr = std::shared_ptr<DapAbstractCommand>(task);
    auto poster = s_poster;

    pool().enqueue([taskPtr, params, callback, poster]()
    {
        DapJsonValue result;
        try
        {
            result = taskPtr->executeCommand(params);
            dapInfo() << LOG_TAG << "Command completed:" << taskPtr->name();
        }
        catch(const std::exception& e)
        {
            dapError() << LOG_TAG << "Exception in" << taskPtr->name() << ":" << e.what();
            DapJsonObject err;
            err.insert("error", DapJsonValue(std::string("Exception: ") + e.what()));
            result = DapJsonValue(err);
        }
        catch(...)
        {
            dapError() << LOG_TAG << "Unknown exception in" << taskPtr->name();
            DapJsonObject err;
            err.insert("error", DapJsonValue(std::string("Unknown exception")));
            result = DapJsonValue(err);
        }

        if(callback)
        {
            if(poster)
            {
                poster([callback, result]()
                {
                    callback(result);
                });
            }
            else
            {
                callback(result);
            }
        }
    });
}
