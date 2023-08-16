#ifndef WORDSBOOK_H
#define WORDSBOOK_H

#include <QObject>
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
#include <QDataStream>

#ifdef Q_OS_WIN
#include "registry.h"
#define PRIV_CERT_PATH QString("%1/cellframe-node/var/lib/ca/").arg(regGetUsrPath())
#define PUB_CERT_PATH QString("%1/cellframe-node/share/ca/").arg(regGetUsrPath())
#define NETWORKS_PATH QString("%1/cellframe-node/etc/network/").arg(regGetUsrPath())
#endif

#ifdef Q_OS_MAC
#include <sys/stat.h>
#define PUB_CERT_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/share/ca/").arg(getenv("USER"))
#define PRIV_CERT_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/var/lib/ca/").arg(getenv("USER"))
#define NETWORKS_PATH QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/etc/network/").arg(getenv("USER"))
#endif

#ifdef Q_OS_LINUX
#include <sys/stat.h>
#define PUB_CERT_PATH QString("/opt/cellframe-node/share/ca")
#define PRIV_CERT_PATH QString("/opt/cellframe-node/var/lib/ca")
#define NETWORKS_PATH QString("/opt/cellframe-node/etc/network/")
#endif

class WordsBook : public QObject
{
    Q_OBJECT
public:
    explicit WordsBook(QString cliPath, QObject *parent = nullptr);

    QVariantList getTreeWords(QString value);

public:

    QString m_sCliPath;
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

    QList <QStringList> cliData;


    QString m_pathWords;



private:

    void cliDataPreparation();


    QStringList cmdCommand(QString command);
    void parseTree(QString command);

    QString leftOrCommand(QString command, int i);
    QString rightOrCommand(QString command, int i);

    void parseAllCommands(const QString& asAnswer);
    void parseAllCommandsParams(const QStringList& asAnswer);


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
    void initBook();
    void updateValues();

private:
    const QString BACKUP = "Backup";
    const QString REGULAR_WALLET_ACTIVE = R"(^Wallet: (\S+)( \((\S+)\))?)"; 
};

#endif // WORDSBOOK_H
