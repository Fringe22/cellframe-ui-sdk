#include <QtTest>
#include <QSignalSpy>

// Define mocking flag before including HttpClient.h
#define DAP_CLIENT_HTTP_MOCK

// Include HttpClient header
#include "../HttpClient.h"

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

/**
 * @brief Mock unit tests for HttpClient class
 */
class HttpClientMockTest : public QObject
{
    Q_OBJECT

private slots:
    // Setup and cleanup
    void init();
    void cleanup();

    // Tests
    void testGetRequest();
    void testPostRequest();
    void testPutRequest();
    void testDeleteRequest();
    void testConnectTimeout();
    void testHeaders();

private:
    // Test instance
    HttpClient* m_client = nullptr;
    
    // Response tracking
    bool m_responseReceived = false;
    bool m_errorReceived = false;
    QByteArray m_responseData;
    int m_statusCode = 0;
};

void HttpClientMockTest::init()
{
    // Reset mocks before each test
    reset_mocks();
    
    // Create client instance
    m_client = new HttpClient("test.example.com", 443);
    
    // Reset response tracking
    m_responseReceived = false;
    m_errorReceived = false;
    m_responseData.clear();
    m_statusCode = 0;
}

void HttpClientMockTest::cleanup()
{
    delete m_client;
    m_client = nullptr;
}

void HttpClientMockTest::testGetRequest()
{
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

void HttpClientMockTest::testPostRequest()
{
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

void HttpClientMockTest::testPutRequest()
{
    // Test data
    QByteArray testData = "{\"update\":true}";
    
    // Perform PUT request
    m_client->Put("/api/update", testData, "application/json",
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
            m_statusCode = statusCode;
        }
    );
    
    // Verify request was called correctly
    QVERIFY(api_calls_count > 0);
    QVERIFY(put_calls_count > 0);
    QVERIFY(mock_put_called_correctly);
    
    // Verify response callback was called
    QVERIFY(m_responseReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(m_responseData.contains("success"));
}

void HttpClientMockTest::testDeleteRequest()
{
    // Perform DELETE request
    m_client->Delete("/api/delete",
        [this](const void* data, size_t size, int statusCode) {
            m_responseReceived = true;
            m_responseData = QByteArray(static_cast<const char*>(data), size);
            m_statusCode = statusCode;
        }
    );
    
    // Verify request was called correctly
    QVERIFY(api_calls_count > 0);
    QVERIFY(delete_calls_count > 0);
    QVERIFY(mock_delete_called_correctly);
    
    // Verify response callback was called
    QVERIFY(m_responseReceived);
    QCOMPARE(m_statusCode, 200);
    QVERIFY(m_responseData.contains("success"));
}

void HttpClientMockTest::testConnectTimeout()
{
    // Set timeout
    m_client->setConnectTimeout(5000);
    
    // Perform a request to trigger timeout setting
    m_client->Get("/api/test", [](const void*, size_t, int){});
    
    // Verify timeout was set correctly
    QVERIFY(timeout_calls_count > 0);
    QCOMPARE(mock_connect_timeout_ms, 5000);
}

void HttpClientMockTest::testHeaders()
{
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

QTEST_MAIN(HttpClientMockTest)
#include "HttpClientMockTest.moc" 