/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapWsClientWorker.h"

#include <QDebug>
#include <QMetaObject>

#define LOG_TAG "[DapWsClientWorker]"

namespace DapWebSocket {

DapWsClientWorker::DapWsClientWorker(QObject* parent)
    : QObject(parent)
    , m_thread(new QThread())
    , m_clientFactory(nullptr)
{
    m_thread->setObjectName("DapWsThread");
    qInfo() << LOG_TAG << "Created";
}

DapWsClientWorker::DapWsClientWorker(ClientFactory factory, QObject* parent)
    : QObject(parent)
    , m_thread(new QThread())
    , m_clientFactory(factory)
{
    m_thread->setObjectName("DapWsThread");
    qInfo() << LOG_TAG << "Created with custom client factory";
}

DapWsClientWorker::~DapWsClientWorker() {
    stop();
    delete m_thread;
    m_thread = nullptr;
    qInfo() << LOG_TAG << "Destroyed";
}

void DapWsClientWorker::setConfig(const ClientConfig& config) {
    QMutexLocker locker(&m_mutex);
    m_config = config;
    
    // If client already exists, update its config too
    if (m_client) {
        QMetaObject::invokeMethod(m_client, [this, config]() {
            m_client->setConfig(config);
        }, Qt::QueuedConnection);
    }
}

void DapWsClientWorker::start() {
    QMutexLocker locker(&m_mutex);
    if (m_started) {
        qWarning() << LOG_TAG << "Already started";
        return;
    }
    
    qInfo() << LOG_TAG << "Starting worker thread...";
    
    // Create client using factory or default
    if (m_clientFactory) {
        m_client = m_clientFactory();
    } else {
        m_client = new DapWsClient(m_config);
    }
    
    // If factory was used, still apply config
    if (m_clientFactory) {
        m_client->setConfig(m_config);
    }
    
    // Move to worker thread
    m_client->moveToThread(m_thread);
    
    // Setup signal forwarding and internal connections
    setupConnections();
    
    // Cleanup when thread finishes
    QObject::connect(m_thread, &QThread::finished, m_client, &QObject::deleteLater);
    
    // Start the thread
    m_thread->start();
    m_started = true;
    
    qInfo() << LOG_TAG << "Worker thread started";
}

void DapWsClientWorker::stop() {
    QMutexLocker locker(&m_mutex);
    if (!m_started) {
        return;
    }
    
    qInfo() << LOG_TAG << "Stopping worker thread...";
    
    // Disconnect client first (blocking to ensure it happens)
    if (m_client) {
        QMetaObject::invokeMethod(m_client, [this]() {
            m_client->disconnect(true);
        }, Qt::BlockingQueuedConnection);
    }
    
    // Stop thread
    m_thread->quit();
    if (!m_thread->wait(5000)) {
        qWarning() << LOG_TAG << "Thread didn't stop gracefully, terminating...";
        m_thread->terminate();
        m_thread->wait();
    }
    
    m_client = nullptr;  // Deleted by deleteLater
    m_started = false;
    
    qInfo() << LOG_TAG << "Worker thread stopped";
}

bool DapWsClientWorker::isRunning() const {
    QMutexLocker locker(&m_mutex);
    return m_started && m_thread->isRunning();
}

bool DapWsClientWorker::isConnected() const {
    QMutexLocker locker(&m_mutex);
    return m_client && m_client->isConnected();
}

ConnectionState DapWsClientWorker::state() const {
    QMutexLocker locker(&m_mutex);
    return m_client ? m_client->state() : ConnectionState::Disconnected;
}

void DapWsClientWorker::connect(const QString& url) {
    qInfo() << LOG_TAG << "Queuing connect" << (url.isEmpty() ? "(default URL)" : url.left(50));
    emit doConnect(url);
}

void DapWsClientWorker::disconnect(bool disableReconnect) {
    qInfo() << LOG_TAG << "Queuing disconnect";
    emit doDisconnect(disableReconnect);
}

void DapWsClientWorker::sendTextMessage(const QString& message) {
    emit doSendText(message);
}

void DapWsClientWorker::sendBinaryMessage(const QByteArray& data) {
    emit doSendBinary(data);
}

void DapWsClientWorker::setupConnections() {
    if (!m_client) {
        return;
    }
    
    // Forward client signals
    QObject::connect(m_client, &DapWsClient::connected, 
                     this, &DapWsClientWorker::connected);
    QObject::connect(m_client, &DapWsClient::disconnected, 
                     this, &DapWsClientWorker::disconnected);
    QObject::connect(m_client, &DapWsClient::errorOccurred, 
                     this, &DapWsClientWorker::errorOccurred);
    QObject::connect(m_client, &DapWsClient::textMessageReceived, 
                     this, &DapWsClientWorker::textMessageReceived);
    QObject::connect(m_client, &DapWsClient::binaryMessageReceived, 
                     this, &DapWsClientWorker::binaryMessageReceived);
    QObject::connect(m_client, &DapWsClient::stateChanged, 
                     this, &DapWsClientWorker::stateChanged);
    
    // Connect internal signals to client slots (queued for thread safety)
    QObject::connect(this, &DapWsClientWorker::doConnect, m_client, [this](const QString& url) {
        m_client->connect(url);
    }, Qt::QueuedConnection);
    
    QObject::connect(this, &DapWsClientWorker::doDisconnect, m_client, [this](bool disableReconnect) {
        m_client->disconnect(disableReconnect);
    }, Qt::QueuedConnection);
    
    QObject::connect(this, &DapWsClientWorker::doSendText, m_client, [this](const QString& msg) {
        m_client->sendTextMessage(msg);
    }, Qt::QueuedConnection);
    
    QObject::connect(this, &DapWsClientWorker::doSendBinary, m_client, [this](const QByteArray& data) {
        m_client->sendBinaryMessage(data);
    }, Qt::QueuedConnection);
}

} // namespace DapWebSocket

