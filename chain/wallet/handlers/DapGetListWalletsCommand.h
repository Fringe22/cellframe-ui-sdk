#ifndef DAPGETLISTWALLETSCOMMAND_H
#define DAPGETLISTWALLETSCOMMAND_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QByteArray>

#include "DapAbstractCommand.h"

class DapGetListWalletsCommand : public DapAbstractCommand
{
public:
    DapGetListWalletsCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
    void notifedFromService(const QVariant &rcvData = QVariant()) override;
    void notifyToClient(const QVariant &args = QVariant()) override;
private:
    QJsonArray getJson(const QMap<QString,QString>& list);
private:
    const QString BACKUP = "Backup";
    const QString REGULAR_WALLET_ACTIVE = R"(^Wallet: (\S+)( \((\S+)\))?)";
};

#endif // DAPGETLISTWALLETSCOMMAND_H
