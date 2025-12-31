#pragma once
#include <QString>
#include <QDebug>
#include <QProcess>
#include <QObject>
#include <QMap>
#include <QJsonValue>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QDateTime>
#include <QPair>

#include <QIODevice>
#include <QLocalSocket>
#include <QTcpSocket>
#include <QVariant>
#include "CommandKeys.h"
#include "../handlers/CommandType.h"
#include "Helpers/OperationContext.h"

namespace Dap
{
    struct JsonCommandsRespond
    {
        QJsonValue result;
        QJsonValue error;
    };
}

/**
 * @brief Base class for all node request validators/executors
 * 
 * Requests receive execution context via constructor:
 *   DapListNetworksRequest(opContext).requestToNode(params)
 * 
 * This provides access to:
 * - nodeUrl, nodeMode (routing)
 * - walletAddress, walletPath (wallet context)
 * - sessionId, etc.
 * 
 * Separates routing/context from command parameters cleanly.
 */
class DapRequestBase : public QObject
{
    Q_OBJECT
public:
    DapRequestBase(QObject *parent = nullptr);
    
    /// Constructor with full operation context (preferred)
    explicit DapRequestBase(const OperationContext& context, QObject *parent = nullptr);

    virtual QVariant requestToNode(const QVariantMap& a_params) = 0;

    static Dap::JsonCommandsRespond getJsonResult(const QVariant& resultVar, const QString &command);

    static QString getError(const QJsonValue &json);
 
    static bool testJsonBlock(bool expression, const QString& message, const QString& commentForLog);

protected:
    /// Get nodeUrl from context (preferred) or params (fallback for backward compat)
    QString getNodeUrl(const QVariantMap& params = {}) const;
    
    /// Get nodeMode from context
    QString getNodeMode() const { return m_context.nodeMode; }
    
    /// Get full operation context
    const OperationContext& context() const { return m_context; }
    
    QVariant requestToNodeJSON(QString cmd, const QString &nodeUrl);
    QVariant requestToNodeCLI(QString cmd, const QString &nodeUrl);

    QVariant getError(const QString& message);
    
    /// Operation context (set via constructor)
    OperationContext m_context;
};

