#include <QCoreApplication>
#include <QDebug>
#include <QThread>
#include <QTimer>

// Define mocking flag
#define DAP_CLIENT_HTTP_MOCK

// Mock the required types for test example
typedef int http_status_code_t;
typedef void (*dap_client_http_callback_data_t)(void*, size_t, void*, http_status_code_t);
typedef void (*dap_client_http_callback_error_t)(int, void*);

// Простая мок-реализация функций DAP SDK
extern "C" {
    void dap_client_http_set_connect_timeout_ms(int ms) {
        qDebug() << "Mock: Set timeout to" << ms << "ms";
    }
    
    int dap_client_http_request(
        void* worker,
        const char* addr,
        uint16_t port,
        const char* method,
        const char* content_type,
        const char* path,
        const void* data,
        size_t data_size,
        void* cookie,
        dap_client_http_callback_data_t response_callback,
        dap_client_http_callback_error_t error_callback,
        void* arg,
        char* custom_headers)
    {
        qDebug() << "Mock: HTTP" << method << "request to" << addr << ":" << port << path;
        
        if (custom_headers) {
            qDebug() << "Mock: Headers:" << custom_headers;
        }
        
        if (data && data_size > 0) {
            QByteArray requestData(static_cast<const char*>(data), data_size);
            qDebug() << "Mock: Request data:" << requestData;
        }
        
        // Эмулируем задержку сети
        QThread::msleep(100);
        
        // Эмулируем успешный ответ
        const char* mockResponse = "{\"success\":true,\"data\":\"mock response\"}";
        
        // Вызываем колбэк с ответом
        response_callback((void*)mockResponse, strlen(mockResponse), arg, 200);
        
        return 0;
    }
}

// Упрощенная реализация HttpClient для примера
class HttpClient : public QObject
{
    Q_OBJECT
public:
    using ResponseCallback = std::function<void(const void* data, size_t dataSize, int statusCode)>;
    using ErrorCallback = std::function<void(int errorCode, const QString& errorMsg)>;
    
    HttpClient(const QString& host, quint16 port, QObject *parent = nullptr)
        : QObject(parent), m_host(host), m_port(port), m_connectTimeoutMs(5000) {}
    
    void Get(const QString& path, ResponseCallback responseCallback, 
             ErrorCallback errorCallback = nullptr)
    {
        qDebug() << "HttpClient: Executing GET request to" << path;
        sendRequest("GET", path, nullptr, 0, "text/plain", "", responseCallback, errorCallback);
    }
    
    void Post(const QString& path, const QByteArray& data, const QString& contentType,
              ResponseCallback responseCallback, ErrorCallback errorCallback = nullptr)
    {
        qDebug() << "HttpClient: Executing POST request to" << path;
        sendRequest("POST", path, data.constData(), data.size(), contentType, "", 
                   responseCallback, errorCallback);
    }
    
    void setConnectTimeout(int timeoutMs) {
        m_connectTimeoutMs = timeoutMs;
        dap_client_http_set_connect_timeout_ms(timeoutMs);
    }
    
private:
    void sendRequest(const QString& method, const QString& path, const void* data, 
                    size_t dataSize, const QString& contentType, const QString& headers,
                    ResponseCallback responseCallback, ErrorCallback errorCallback)
    {
        // Установка таймаута соединения
        dap_client_http_set_connect_timeout_ms(m_connectTimeoutMs);
        
        // Создаем контекст для колбэков
        struct CallbackContext {
            ResponseCallback responseCallback;
            ErrorCallback errorCallback;
            HttpClient* client;
        };
        
        CallbackContext* context = new CallbackContext {
            responseCallback,
            errorCallback,
            this
        };
        
        // Вызываем метод HTTP-запроса
        dap_client_http_request(
            nullptr,
            qPrintable(m_host),
            m_port,
            qPrintable(method),
            qPrintable(contentType),
            qPrintable(path),
            data,
            dataSize,
            nullptr,
            [](void* response, size_t response_size, void* obj, http_status_code_t status_code) {
                // Колбэк для ответа
                auto context = static_cast<CallbackContext*>(obj);
                if (context && context->responseCallback) {
                    context->responseCallback(response, response_size, status_code);
                }
                delete context;
            },
            [](int err_code, void* obj) {
                // Колбэк для ошибки
                auto context = static_cast<CallbackContext*>(obj);
                if (context && context->errorCallback) {
                    QString errorMsg = QString("HTTP error (%1)").arg(err_code);
                    context->errorCallback(err_code, errorMsg);
                }
                delete context;
            },
            context,
            headers.isEmpty() ? nullptr : const_cast<char*>(qPrintable(headers))
        );
    }
    
    QString m_host;
    quint16 m_port;
    int m_connectTimeoutMs;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    // Создаем экземпляр HttpClient
    HttpClient client("api.example.com", 443);
    
    // Устанавливаем таймаут
    client.setConnectTimeout(10000);
    
    // Выполняем GET запрос
    client.Get("/api/data", 
        [](const void* data, size_t size, int statusCode) {
            QByteArray response(static_cast<const char*>(data), size);
            qDebug() << "GET response received:";
            qDebug() << "Status:" << statusCode;
            qDebug() << "Body:" << response;
        },
        [](int errorCode, const QString& errorMsg) {
            qDebug() << "GET error:" << errorMsg << "(" << errorCode << ")";
        }
    );
    
    // Выполняем POST запрос с JSON данными
    QByteArray jsonData = R"({"name":"Test","value":123})";
    client.Post("/api/create", jsonData, "application/json",
        [](const void* data, size_t size, int statusCode) {
            QByteArray response(static_cast<const char*>(data), size);
            qDebug() << "POST response received:";
            qDebug() << "Status:" << statusCode;
            qDebug() << "Body:" << response;
        },
        [](int errorCode, const QString& errorMsg) {
            qDebug() << "POST error:" << errorMsg << "(" << errorCode << ")";
        }
    );
    
    // Завершаем приложение через 1 секунду
    QTimer::singleShot(1000, &app, &QCoreApplication::quit);
    
    return app.exec();
}

#include "SimpleExample.moc" 