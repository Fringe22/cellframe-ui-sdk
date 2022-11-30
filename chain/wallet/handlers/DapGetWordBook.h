#ifndef DAPGETWORDBOOK_H
#define DAPGETWORDBOOK_H

#include <QProcess>
#include <QString>
#include <QStringList>
#include <QMap>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QRegularExpressionMatchIterator>
#include <DapWallet.h>
#include <QDataStream>
#include <QIODevice>
#include <QEventLoop>
#include <QtConcurrent/QtConcurrent>

#include "DapAbstractCommand.h"

#ifdef Q_OS_WIN
#include "registry.h"
#define PRIV_CERT_PATH QString("%1/cellframe-node/var/lib/ca/").arg(regGetUsrPath())
#define PUB_CERT_PATH QString("%1/cellframe-node/share/ca/").arg(regGetUsrPath())
#define NETWORKS_PATH QString("%1/cellframe-node/etc/network/").arg(regGetUsrPath())
#endif

#ifdef Q_OS_MAC
#define PUB_CERT_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/share/ca/").arg(getenv("USER"))
#define PRIV_CERT_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/var/lib/ca/").arg(getenv("USER"))
#define NETWORKS_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/etc/network/").arg(getenv("USER"))
#endif

#ifdef Q_OS_LINUX
#define PUB_CERT_PATH QString("/opt/cellframe-node/share/ca")
#define PRIV_CERT_PATH QString("/opt/cellframe-node/var/lib/ca")
#define NETWORKS_PATH QString("/opt/cellframe-node/etc/network/")
#endif

class DapGetWordBook : public DapAbstractCommand
{
public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    explicit DapGetWordBook(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public:

    bool isInit;

    struct commandTree
    {
        QString data;
        QList<commandTree*> children;

        commandTree append(QStringList command);
        void debugTree(commandTree *tree);
    };

    QMap<QString, commandTree> words;

    QStringList commands;
    QStringList parsedCommands;
    QVariantMap commandsParams;

    QStringList pubCerts;
    QStringList privCerts;
    QStringList networks;
    QStringList wallets;
    QStringList tokens;
    QStringList chains;
    QMap<QString, QStringList> netChains;
    QMap<QString, QStringList> chainNets;
    QMap<QString, QStringList> mempoolTokens;



private:

    void initBook();
    QStringList cmdCommand(QString command);
    void parseTree(QString command);

    QString leftOrCommand(QString command, int i);
    QString rightOrCommand(QString command, int i);

    void parseAllCommands(const QString& asAnswer);
    void parseAllCommandsParams(const QStringList& asAnswer);

    QVariantList getTreeWords(QString value);
    int maxLengthText(QVariantList list);

    void _getCerts();
    void _getChains();
    void _getMempoolTokens();
    void _getWallets();

    QStringList getPubCerts(){return pubCerts;};
    QStringList getPrivCerts(){return privCerts;};
    QStringList getNetworks(){return networks;};
    QStringList getWallets(){return wallets;};
    QStringList getTokens(){return tokens;};
    QStringList getAllChains(){return chains;};
    QStringList getChainsByNetwork(const QString &netName){return netChains[netName];};
    QStringList getNetworkByChain(const QString &chainName){return chainNets[chainName];};
    QStringList getAllMempoolTokens();
    QStringList getMempoolTokensByNetwork(const QString &netName){return mempoolTokens[netName];};

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &arg1 = QVariant(), const QVariant &arg2 = QVariant(),    //original
                             const QVariant &arg3 = QVariant(), const QVariant &arg4 = QVariant(),
                             const QVariant &arg5 = QVariant(), const QVariant &arg6 = QVariant(),
                             const QVariant &arg7 = QVariant(), const QVariant &arg8 = QVariant(),
                             const QVariant &arg9 = QVariant(), const QVariant &arg10 = QVariant()) override;
};
#endif // DAPGETWORDBOOK_H
