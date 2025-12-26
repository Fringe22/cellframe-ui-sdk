#ifndef DAPABSTRACTCOMMAND_H
#define DAPABSTRACTCOMMAND_H

#include <QObject>
#include <QVariant>
#include <QRegularExpression>

#include "Helpers/CommandKeys.h"
#include "Helpers/OperationContext.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

// Forward declarations
namespace CommandExecution {
    class IExecutionSession;
}
class IManagerProvider;

class DapAbstractCommand : public QObject
{
    Q_OBJECT
public:
    const QString& getName() const {return m_sName;}
    
    /// Set execution session context
    void setSession(CommandExecution::IExecutionSession* session) { m_session = session; }
    
    /// Get execution session context
    CommandExecution::IExecutionSession* session() const { return m_session; }
    
    /// Set operation context (internal wallet data)
    void setOperationContext(const OperationContext& ctx) { m_opContext = ctx; }
    
    /// Get operation context
    OperationContext& operationContext() { return m_opContext; }
    const OperationContext& operationContext() const { return m_opContext; }
    
    /// Get node URL from operation context (convenience accessor)
    const QString& nodeUrl() const { return m_opContext.nodeUrl; }
    
    /// Get node mode from operation context (convenience accessor)  
    const QString& nodeMode() const { return m_opContext.nodeMode; }

    /// Structure for collecting node errors
    struct NodeErrorResult
    {
        bool hasErrors = false;
        QString message;
        QJsonArray errors;
    };

    /// Collect and parse errors from node JSON response
    static NodeErrorResult collectNodeErrors(const QJsonObject& request);
signals:
    /// This signal is for the case if we are working without a service
    /// and just need to get a response from the node
    void toDataSignal(const QVariant &args);
    /// A signal sending a response from the node and converted in the right way
    void dataGetedSignal(const QVariant& reply);

public slots:
    /// The slot is needed for multithreading so that all
    /// processing takes place in the service stream.
    void replyToClient(const QVariant &args);

    virtual QVariant respondToClient(const QVariant &args = QVariant());

    /// Force stop all background operations immediately (called during shutdown)
    virtual void forceStopAllOperations() {
        qDebug() << "[" << getName() << "] forceStopAllOperations() called - default implementation (no operations to stop)";
        m_shuttingDown = true;
    }

    /// Check if application is shutting down (handlers should abort operations)
    bool isShuttingDown() const { return m_shuttingDown; }

protected:
    explicit DapAbstractCommand(const QString &asServiceName, QObject *parent = nullptr);

    virtual void initRegularRequestController() {}
    QString getParamsByKey(const QString& key, const  QStringList& params);
    static QString checkFeeInfo(QVariantMap& data);
    
    /**
     * @brief Get manager provider interface (wallets, networks, fees)
     * 
     * Provides access to IManagerProvider via CommandRouter singleton.
     * CommandRouter must be initialized before calling this method.
     * 
     * @return IManagerProvider* or nullptr if CommandRouter not initialized
     */
    IManagerProvider* getManagerProvider();
protected:
    /// Parent.
    QObject * m_parent {nullptr};

    /// Common result key for json-rpc
    const QString RESULT_KEY = "result";

    const QString ERROR_KEY = "error";
    const QString WALLET_NON_ACTIVE_KEY = "non-Active";

    QString m_sName;
    bool m_shuttingDown = false; /// Flag to indicate if application is shutting down
    
    /// Execution session context (if command is run via session)
    CommandExecution::IExecutionSession* m_session = nullptr;
    
    /// Operation context - internal wallet data (queueHash, fee, wallet enrichment)
    OperationContext m_opContext;
};

#endif // DAPABSTRACTCOMMAND_H
