#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>
#include <functional>
#include <QList>

/**
 * @brief Mock class for DapTaskRunner to isolate unit tests from external dependencies
 */
class MockDapTaskRunner
{
public:
    struct CallRecord
    {
        QString command;
        QVariantMap params;
    };

    static MockDapTaskRunner& instance()
    {
        static MockDapTaskRunner s_instance;
        return s_instance;
    }

    void reset()
    {
        m_calls.clear();
        m_nextResponse = QVariant();
        m_responseCallback = nullptr;
    }

    void setNextResponse(const QVariant& response)
    {
        m_nextResponse = response;
    }

    void setResponseCallback(std::function<QVariant(const QString&, const QVariantMap&)> callback)
    {
        m_responseCallback = callback;
    }

    template<typename T>
    static void run(const QString& command, const QVariantMap& params, T* receiver, void (T::*method)(const QVariant&))
    {
        auto& mock = instance();
        mock.m_calls.append({command, params});

        QVariant response;
        if(mock.m_responseCallback)
        {
            response = mock.m_responseCallback(command, params);
        }
        else
        {
            response = mock.m_nextResponse;
        }

        if(receiver && method)
        {
            (receiver->*method)(response);
        }
    }

    static void run(const QString& command, const QVariantMap& params, std::function<void(const QVariant&)> callback)
    {
        auto& mock = instance();
        mock.m_calls.append({command, params});

        QVariant response;
        if(mock.m_responseCallback)
        {
            response = mock.m_responseCallback(command, params);
        }
        else
        {
            response = mock.m_nextResponse;
        }

        if(callback)
        {
            callback(response);
        }
    }

    const QList<CallRecord>& calls() const { return m_calls; }
    int callCount() const { return m_calls.size(); }
    
    bool wasCommandCalled(const QString& command) const
    {
        for(const auto& call : m_calls)
        {
            if(call.command == command)
            {
                return true;
            }
        }
        return false;
    }

    CallRecord lastCall() const
    {
        if(m_calls.isEmpty())
        {
            return {};
        }
        return m_calls.last();
    }

private:
    MockDapTaskRunner() = default;
    QList<CallRecord> m_calls;
    QVariant m_nextResponse;
    std::function<QVariant(const QString&, const QVariantMap&)> m_responseCallback;
};

