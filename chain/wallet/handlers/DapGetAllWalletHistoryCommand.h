#ifndef DAPGETALLWALLETHISTORYCOMMAND_H
#define DAPGETALLWALLETHISTORYCOMMAND_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QDate>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QStringList>

//#include "DapWallet.h"
//#include "DapWalletHistoryEvent.h"
#include "DapAbstractCommand.h"

#include "dap_chain_common.h"

class DapGetAllWalletHistoryCommand : public DapAbstractCommand
{
public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    /// @param asCliPath The path to cli nodes.
    DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QString lastResult;
    QSet<QString> lastHashSet;

    QSet<QString> feeFlags;
};

#endif // DAPGETALLWALLETHISTORYCOMMAND_H
