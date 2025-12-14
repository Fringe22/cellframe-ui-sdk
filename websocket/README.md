# DapWebSocket Module

Generic WebSocket client module for Cellframe applications.

## Features

- **Automatic Reconnection** - Exponential backoff reconnection strategy
- **Ping/Pong Keepalive** - Configurable heartbeat to detect connection issues
- **SSL/TLS Support** - Secure WebSocket connections (wss://)
- **Worker Thread** - Run WebSocket in dedicated thread for background operation
- **Thread-Safe** - All public methods are thread-safe
- **Extensible** - Easy to subclass for custom protocols

## Components

### 1. DapWsClient

Base WebSocket client with reconnection and keepalive.

```cpp
#include "DapWsClient.h"

using namespace DapWebSocket;

// Configure
ClientConfig config;
config.url = "wss://example.com/ws";
config.pingIntervalMs = 30000;
config.autoReconnect = true;
config.reconnectMaxAttempts = 5;

// Create and connect
DapWsClient client(config);
client.connect();

// Send messages
client.sendTextMessage("Hello");
client.sendBinaryMessage(QByteArray::fromHex("deadbeef"));

// Handle signals
connect(&client, &DapWsClient::connected, []() { ... });
connect(&client, &DapWsClient::textMessageReceived, [](const QString& msg) { ... });
```

### 2. DapWsClientWorker

Wrapper for running DapWsClient in a dedicated thread.

```cpp
#include "DapWsClientWorker.h"

DapWsClientWorker worker;

// Configure before starting
ClientConfig config;
config.url = "wss://example.com/ws";
worker.setConfig(config);

// Start worker thread
worker.start();

// All operations are thread-safe
worker.connect();
worker.sendTextMessage("Hello from another thread");

// Stop when done
worker.stop();
```

## Custom Client Example

Create a custom client by subclassing:

```cpp
class MyApiClient : public DapWsClient {
    Q_OBJECT
public:
    MyApiClient(const QString& apiKey) : m_apiKey(apiKey) {}
    
protected:
    // Override to add custom authentication
    QUrl buildConnectionUrl(const QString& baseUrl) override {
        QUrl url(baseUrl);
        QUrlQuery query;
        query.addQueryItem("api_key", m_apiKey);
        url.setQuery(query);
        return url;
    }
    
    // Override to add custom headers
    void configureRequest(QNetworkRequest& request) override {
        DapWsClient::configureRequest(request);
        request.setRawHeader("X-Api-Key", m_apiKey.toUtf8());
    }
    
private:
    QString m_apiKey;
};
```

## Configuration Options

| Option | Type | Default | Description |
|--------|------|---------|-------------|
| `url` | QString | "" | WebSocket URL (ws:// or wss://) |
| `pingIntervalMs` | int | 30000 | Ping interval in milliseconds |
| `reconnectMaxAttempts` | int | 5 | Maximum reconnection attempts |
| `reconnectBaseDelayMs` | int | 1000 | Base delay for exponential backoff |
| `reconnectMaxDelayMs` | int | 30000 | Maximum reconnection delay |
| `autoReconnect` | bool | true | Enable automatic reconnection |
| `userAgent` | QString | "Cellframe/1.0" | User-Agent header |
| `origin` | QString | "" | Origin header |
| `verifyPeer` | bool | true | Verify SSL peer certificate |

## Integration with WalletConnect

The WalletConnect module uses this websocket module:

```cpp
// WcRelay inherits from DapWsClient
class WcRelay : public DapWebSocket::DapWsClient {
    // WalletConnect-specific: JWT authentication
    QUrl buildConnectionUrl(const QString& baseUrl) override {
        return QUrl(buildAuthenticatedRelayUrl(baseUrl, m_projectId, m_authKeyPair));
    }
    
    // Implements JSON-RPC for IRN protocol internally
    void subscribe(const QString& topic);
    void publish(const QString& topic, const QString& message, int tag);
};
```

## Thread Model

```
┌─────────────────┐     ┌──────────────────┐
│   Main Thread   │     │   Worker Thread  │
├─────────────────┤     ├──────────────────┤
│                 │     │                  │
│  DapWsClient-   │────►│  DapWsClient     │
│  Worker         │     │                  │
│  (thread-safe)  │◄────│  QWebSocket      │
│                 │     │  QTimer (ping)   │
└─────────────────┘     └──────────────────┘
```

## Dependencies

- Qt6::Core
- Qt6::Network
- Qt6::WebSockets

## License

GNU General Public License - DeM Labs Inc.
