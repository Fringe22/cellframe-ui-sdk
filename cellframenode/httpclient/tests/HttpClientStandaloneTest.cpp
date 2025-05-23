#include <QtTest>
#include <QSignalSpy>

// Define mocking flag before including HttpClient.h
#define DAP_CLIENT_HTTP_MOCK

// Mock the required types for standalone testing
typedef int http_status_code_t;
typedef void (*dap_client_http_callback_data_t)(void*, size_t, void*, http_status_code_t);
typedef void (*dap_client_http_callback_error_t)(int, void*);

// Mock functions for dap_client_http API
extern "C" {
    // Function call counters
    static int api_calls_count = 0;
    static int get_calls_count = 0;
    static int post_calls_count = 0;
    static int put_calls_count = 0;
    static int delete_calls_count = 0;
    static int timeout_calls_count = 0;
    
    // Flags indicating that functions were called with correct parameters
    static bool mock_get_called_correctly = false;
    static bool mock_post_called_correctly = false;
    static bool mock_put_called_correctly = false;
    static bool mock_delete_called_correctly = false;
    static bool mock_headers_called_correctly = false;
    
    // Data for API call verification
    static int mock_connect_timeout_ms = 0;
    
    // Mock for connect timeout function
    void dap_client_http_set_connect_timeout_ms(int ms) {
        timeout_calls_count++;
        mock_connect_timeout_ms = ms;
    }
    
    // Mock for request function that captures parameters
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
        api_calls_count++;
        
        // Check GET method
        if (method && strcmp(method, "GET") == 0) {
            get_calls_count++;
            
            // Check parameters for GET request
            bool host_ok = (addr && strcmp(addr, "test.example.com") == 0);
            bool port_ok = (port == 443);
            bool path_ok = false;
            
            if (path) {
                if (strcmp(path, "/api/test") == 0) {
                    path_ok = true;
                }
            }
            
            bool content_type_ok = false;
            if (content_type && strcmp(content_type, "text/plain") == 0) {
                content_type_ok = true;
            }
            
            // Check headers
            if (custom_headers && strstr(custom_headers, "Authorization: Bearer token123") != NULL) {
                mock_headers_called_correctly = true;
            }
            
            mock_get_called_correctly = host_ok && port_ok && path_ok && content_type_ok;
        }
        // Check POST method
        else if (method && strcmp(method, "POST") == 0) {
            post_calls_count++;
            
            // Check parameters for POST request
            bool host_ok = (addr && strcmp(addr, "test.example.com") == 0);
            bool port_ok = (port == 443);
            bool path_ok = false;
            
            if (path) {
                if (strcmp(path, "/api/create") == 0) {
                    path_ok = true;
                }
            }
            
            bool content_type_ok = false;
            if (content_type && strcmp(content_type, "application/json") == 0) {
                content_type_ok = true;
            }
            
            // Check request body
            bool data_ok = (data != nullptr && data_size > 0);
            
            mock_post_called_correctly = host_ok && port_ok && path_ok && content_type_ok && data_ok;
        }
        // Check PUT method
        else if (method && strcmp(method, "PUT") == 0) {
            put_calls_count++;
            
            // Check parameters for PUT request
            bool host_ok = (addr && strcmp(addr, "test.example.com") == 0);
            bool port_ok = (port == 443);
            bool path_ok = false;
            
            if (path) {
                if (strcmp(path, "/api/update") == 0) {
                    path_ok = true;
                }
            }
            
            bool content_type_ok = false;
            if (content_type && strcmp(content_type, "application/json") == 0) {
                content_type_ok = true;
            }
            
            // Check request body
            bool data_ok = (data != nullptr && data_size > 0);
            
            mock_put_called_correctly = host_ok && port_ok && path_ok && content_type_ok && data_ok;
        }
        // Check DELETE method
        else if (method && strcmp(method, "DELETE") == 0) {
            delete_calls_count++;
            
            // Check parameters for DELETE request
            bool host_ok = (addr && strcmp(addr, "test.example.com") == 0);
            bool port_ok = (port == 443);
            bool path_ok = false;
            
            if (path) {
                if (strcmp(path, "/api/delete") == 0) {
                    path_ok = true;
                }
            }
            
            bool content_type_ok = false;
            if (content_type && strcmp(content_type, "text/plain") == 0) {
                content_type_ok = true;
            }
            
            mock_delete_called_correctly = host_ok && port_ok && path_ok && content_type_ok;
        }
        
        // Call the success callback with mock data to simulate response
        // Create mock response data
        const char* mockResponse = "{\"success\":true,\"mock\":\"response\"}";
        
        // Call the callback to simulate response
        response_callback((void*)mockResponse, strlen(mockResponse), arg, 200);
        
        return 0;
    }
    
    // Reset all mock variables
    void reset_mocks() {
        api_calls_count = 0;
        get_calls_count = 0;
        post_calls_count = 0;
        put_calls_count = 0;
        delete_calls_count = 0;
        timeout_calls_count = 0;
        
        mock_get_called_correctly = false;
        mock_post_called_correctly = false;
        mock_put_called_correctly = false;
        mock_delete_called_correctly = false;
        mock_headers_called_correctly = false;
        
        mock_connect_timeout_ms = 0;
    }
}

// Include a simplified version of HttpClient.h
#include <QObject>
#include <QString>
#include <QByteArray>
#include <QMap>
#include <functional>

/**
 * @brief HttpClient class for testing - Simplified version
 */
class HttpClient : public QObject
{
    Q_OBJECT
public:
    using ResponseCallback = std::function<void(const void* data, size_t dataSize, int statusCode)>;
    using ErrorCallback = std::function<void(int errorCode, const QString& errorMsg)>;

    explicit HttpClient(QObject *parent = nullptr)
        : QObject(parent), m_host(""), m_port(0), m_connectTimeoutMs(20000) {}
    
    HttpClient(const QString& host, quint16 port, QObject *parent = nullptr)
        : QObject(parent), m_host(host), m_port(port), m_connectTimeoutMs(20000) {}
    
    ~HttpClient() {}

    void Get(const QString& path, 
             ResponseCallback responseCallback, 
             ErrorCallback errorCallback = nullptr)
    {
        sendRequest("GET", path, nullptr, 0, "text/plain", "", responseCallback, errorCallback);
    }

    void Get(const QString& path, 
             const QMap<QString, QString>& headers,
             ResponseCallback responseCallback, 
             ErrorCallback errorCallback = nullptr)
    {
        QString headersStr = headersToString(headers);
        sendRequest("GET", path, nullptr, 0, "text/plain", headersStr, responseCallback, errorCallback);
    }

    void Post(const QString& path, 
              const QByteArray& data, 
              const QString& contentType,
              ResponseCallback responseCallback, 
              ErrorCallback errorCallback = nullptr)
    {
        sendRequest("POST", path, data.constData(), data.size(), contentType, "", responseCallback, errorCallback);
    }

    void Post(const QString& path, 
              const QByteArray& data, 
              const QString& contentType,
              const QMap<QString, QString>& headers,
              ResponseCallback responseCallback, 
              ErrorCallback errorCallback = nullptr)
    {
        QString headersStr = headersToString(headers);
        sendRequest("POST", path, data.constData(), data.size(), contentType, headersStr, responseCallback, errorCallback);
    }

    void Put(const QString& path, 
             const QByteArray& data, 
             const QString& contentType,
             ResponseCallback responseCallback, 
             ErrorCallback errorCallback = nullptr)
    {
        sendRequest("PUT", path, data.constData(), data.size(), contentType, "", responseCallback, errorCallback);
    }

    void Delete(const QString& path, 
                ResponseCallback responseCallback, 
                ErrorCallback errorCallback = nullptr)
    {
        sendRequest("DELETE", path, nullptr, 0, "text/plain", "", responseCallback, errorCallback);
    }

    void setHost(const QString& host) { m_host = host; }
    void setPort(quint16 port) { m_port = port; }
    void setConnectTimeout(int timeoutMs) {
        m_connectTimeoutMs = timeoutMs;
        dap_client_http_set_connect_timeout_ms(timeoutMs);
    }

    QString host() const { return m_host; }
    quint16 port() const { return m_port; }

private:
    QString headersToString(const QMap<QString, QString>& headers) {
        QString result;
        QMapIterator<QString, QString> i(headers);
        while (i.hasNext()) {
            i.next();
            result += i.key() + ": " + i.value() + "\r\n";
        }
        return result;
    }

    void sendRequest(const QString& method, 
                     const QString& path, 
                     const void* data, 
                     size_t dataSize, 
                     const QString& contentType,
                     const QString& headers,
                     ResponseCallback responseCallback, 
                     ErrorCallback errorCallback)
    {
        // Set connection timeout
        dap_client_http_set_connect_timeout_ms(m_connectTimeoutMs);

        // Create context for callbacks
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

        // Call dap_client_http_request directly
        dap_client_http_request(
            nullptr,                           // Worker thread (null = auto select)
            qPrintable(m_host),                // Host 
            m_port,                            // Port
            qPrintable(method),                // HTTP method
            qPrintable(contentType),           // Content type
            qPrintable(path),                  // Path
            data,                              // Data (can be nullptr)
            dataSize,                          // Data size
            nullptr,                           // Cookie (not used)
            [](void* response, size_t response_size, void* obj, http_status_code_t status_code) {
                // Response callback
                auto context = static_cast<CallbackContext*>(obj);
                if (context && context->responseCallback) {
                    context->responseCallback(response, response_size, status_code);
                }
                delete context;
            },
            [](int err_code, void* obj) {
                // Error callback
                auto context = static_cast<CallbackContext*>(obj);
                if (context && context->errorCallback) {
                    char errBuf[256] = {0};
                    strerror_r(err_code, errBuf, sizeof(errBuf));
                    QString errorMsg = QString("HTTP error (%1): %2").arg(err_code).arg(errBuf);
                    context->errorCallback(err_code, errorMsg);
                }
                delete context;
            },
            context,                           // Callback context
            headers.isEmpty() ? nullptr : const_cast<char*>(qPrintable(headers)) // Headers
        );
    }

    QString m_host;
    quint16 m_port;
    int m_connectTimeoutMs;
};

/**
 * @brief Standalone test class for HttpClient
 */
class HttpClientStandaloneTest : public QObject
{
    Q_OBJECT

private slots:
    // Setup and cleanup
    void init() {
        reset_mocks();
        m_client = new HttpClient("test.example.com", 443);
        m_responseReceived = false;
        m_errorReceived = false;
        m_responseData.clear();
        m_statusCode = 0;
    }
    
    void cleanup() {
        delete m_client;
        m_client = nullptr;
    }

    // Tests
    void testGetRequest() {
        // Perform GET request
        m_client->Get("/api/test", 
            [this](const void* data, size_t size, int statusCode) {
                m_responseReceived = true;
                m_responseData = QByteArray(static_cast<const char*>(data), size);
                m_statusCode = statusCode;
            }
        );
        
        // Verify request was called correctly
        QVERIFY(api_calls_count > 0);
        QVERIFY(get_calls_count > 0);
        QVERIFY(mock_get_called_correctly);
        
        // Verify response callback was called
        QVERIFY(m_responseReceived);
        QCOMPARE(m_statusCode, 200);
        QVERIFY(m_responseData.contains("success"));
    }
    
    void testPostRequest() {
        // Test data
        QByteArray testData = "{\"key\":\"value\"}";
        
        // Perform POST request
        m_client->Post("/api/create", testData, "application/json",
            [this](const void* data, size_t size, int statusCode) {
                m_responseReceived = true;
                m_responseData = QByteArray(static_cast<const char*>(data), size);
                m_statusCode = statusCode;
            }
        );
        
        // Verify request was called correctly
        QVERIFY(api_calls_count > 0);
        QVERIFY(post_calls_count > 0);
        QVERIFY(mock_post_called_correctly);
        
        // Verify response callback was called
        QVERIFY(m_responseReceived);
        QCOMPARE(m_statusCode, 200);
        QVERIFY(m_responseData.contains("success"));
    }
    
    void testHeaders() {
        // Create headers
        QMap<QString, QString> headers;
        headers["Authorization"] = "Bearer token123";
        headers["User-Agent"] = "HttpClient/Test";
        
        // Perform GET request with custom headers
        m_client->Get("/api/test", headers,
            [this](const void* data, size_t size, int statusCode) {
                m_responseReceived = true;
                m_responseData = QByteArray(static_cast<const char*>(data), size);
                m_statusCode = statusCode;
            }
        );
        
        // Verify request was called with headers
        QVERIFY(api_calls_count > 0);
        QVERIFY(get_calls_count > 0);
        QVERIFY(mock_headers_called_correctly);
    }

private:
    HttpClient* m_client = nullptr;
    bool m_responseReceived = false;
    bool m_errorReceived = false;
    QByteArray m_responseData;
    int m_statusCode = 0;
};

QTEST_MAIN(HttpClientStandaloneTest)
#include "HttpClientStandaloneTest.moc" 