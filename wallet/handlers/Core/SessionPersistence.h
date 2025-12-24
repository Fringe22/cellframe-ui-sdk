/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef SESSION_PERSISTENCE_H
#define SESSION_PERSISTENCE_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <functional>
#include <memory>

namespace CommandExecution {

class IExecutionSession;
class ExecutionSessionBase;

/**
 * @brief Factory function for creating sessions from JSON
 * 
 * Used by SessionPersistence to create session instances.
 * The factory receives the session JSON and returns a new session
 * (or nullptr if creation failed).
 */
using SessionFactory = std::function<std::shared_ptr<ExecutionSessionBase>(const QJsonObject& json)>;

/**
 * @brief Handles persistence of execution sessions to/from disk
 * 
 * SessionPersistence is responsible for:
 * - Saving session state including quotas to disk
 * - Loading session state on application restart
 * - Managing session file lifecycle
 * 
 * File format: JSON with array of session objects.
 * Default location: Same directory as DapTrQueue.bin
 * 
 * Usage:
 * @code
 * auto persistence = SessionPersistence::instance();
 * 
 * // Set session factory for restoration
 * persistence->setSessionFactory([](const QJsonObject& json) {
 *     QString source = json["source"].toString();
 *     if (source == "Web3Http") {
 *         return std::make_shared<Web3HttpSession>(json["sessionId"].toString());
 *     }
 *     // ... other session types
 *     return nullptr;
 * });
 * 
 * // Save single session
 * persistence->saveSession(session);
 * 
 * // Remove session on close
 * persistence->removeSession(sessionId);
 * 
 * // Restore all sessions at startup (call BEFORE loading transaction queue)
 * auto sessions = persistence->loadSessions();
 * @endcode
 * 
 * Thread Safety: All operations are thread-safe.
 */
class SessionPersistence : public QObject {
    Q_OBJECT

public:
    static SessionPersistence* instance();
    
    /**
     * @brief Set directory for session storage
     * 
     * Must be called before any load/save operations.
     * Default: application data directory
     */
    void setStorageDirectory(const QString& path);
    
    /**
     * @brief Get storage directory
     */
    QString storageDirectory() const;
    
    /**
     * @brief Set factory for creating sessions on restore
     * 
     * The factory receives JSON and creates appropriate session type.
     * Must be set before calling loadSessions().
     */
    void setSessionFactory(SessionFactory factory);
    
    /**
     * @brief Save session state to disk
     * 
     * Updates existing session entry or adds new one.
     * Only saves sessions where supportsPersistence() returns true.
     * 
     * @param session Session to save
     */
    void saveSession(const IExecutionSession* session);
    
    /**
     * @brief Remove session from persistent storage
     * 
     * Called when session is terminated.
     * 
     * @param sessionId Session ID to remove
     */
    void removeSession(const QString& sessionId);
    
    /**
     * @brief Check if session exists in persistent storage
     */
    bool hasSession(const QString& sessionId) const;
    
    /**
     * @brief Load all saved sessions from disk
     * 
     * Creates session instances using the configured factory.
     * Sessions that fail to restore are logged and skipped.
     * 
     * @return List of restored sessions
     */
    QList<std::shared_ptr<ExecutionSessionBase>> loadSessions();
    
    /**
     * @brief Get raw JSON for session (for debugging)
     */
    QJsonObject getSessionJson(const QString& sessionId) const;
    
    /**
     * @brief Clear all persisted sessions
     * 
     * Use with caution - removes all session data from disk.
     */
    void clearAllSessions();
    
    /**
     * @brief Get count of persisted sessions
     */
    int sessionCount() const;
    
signals:
    /**
     * @brief Emitted when session is saved
     */
    void sessionSaved(const QString& sessionId);
    
    /**
     * @brief Emitted when session is removed
     */
    void sessionRemoved(const QString& sessionId);
    
    /**
     * @brief Emitted when sessions are loaded
     */
    void sessionsLoaded(int count);
    
private:
    SessionPersistence(QObject* parent = nullptr);
    
    QString filePath() const;
    QJsonArray loadJsonArray() const;
    void saveJsonArray(const QJsonArray& array);
    int findSessionIndex(const QJsonArray& array, const QString& sessionId) const;
    
    QString m_storageDirectory;
    SessionFactory m_sessionFactory;
    
    static const QString SESSIONS_FILE_NAME;
};

} // namespace CommandExecution

#endif // SESSION_PERSISTENCE_H

