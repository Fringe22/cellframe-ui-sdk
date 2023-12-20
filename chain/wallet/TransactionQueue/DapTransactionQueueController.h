#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMap>
#include <QTimer>
#include <QMutex>
#include <QJsonArray>
#include <QDataStream>
#include <QJsonDocument>
#include "../handlers/CommandType.h"

class DapTransactionQueueController: public QObject
{
    Q_OBJECT

    struct DataTransaction
    {
        QString nameCommand = "";
        QString hash = "";
        qint64 time = 0;
        bool isRequest = false;
        QStringList paramCommand = {};
    };

    DapTransactionQueueController(QObject *parent = nullptr);
    ~DapTransactionQueueController();
    static DapTransactionQueueController* s_instance;
public:
    static DapTransactionQueueController* getTransactionController();
    static void deleteTransactionController();

    using CommisionInfoCallback = std::function<Command::NetCommissionInfo(const QString& net)>;

    bool isReady(const QString& networkName);
    void addTransactionHash(const QString& networkName, const QString& hash);
    void addNewTransaction(const QString& nameCommand, const QStringList& paramCommand, const QString &hash ="");
    void clearCurrentTransaction(const QString& networkName);

    QJsonArray getQueueTransactions(const QString& currentWalletName) const;
    bool getAvailableBalance(const QString &walletName, const QString& datoshi, const QString& networkName, const QString &ticker,
                             QString& availableDatoshi, QString& availableCoins);

    void setCommisionInfoCallback(CommisionInfoCallback hendler) { m_commisionInfoCallback = hendler;}
signals:
    void toCreateTransaction(const QString& nameCommand, const QStringList& paramCommand);
    ///                         networkName, hash
    void toGetTransactionData(const QVariant& args);
    ///                     walletName, networkName
    void toGetWalletInfo(const QVariant& args);

public slots:
    void transactionDataReceived(const QVariant& requestData);
    void walletInfoReceived(const QVariant& requestData);

    void onInit();
private slots:
    void updateInfoHash();
    void createTransaction(const QString &networkName);
private:
    void tryStartTransactions();
    void saveToFile();
    void loadFromFaile();

    QJsonDocument getJsonQueue();
    void queueFromJason(const QJsonDocument& document);

    Command::NetCommissionInfo getCommisionInfo(const QString& net) const;
private:
    QTimer *m_requestTimer;
    QMutex m_mutex;

    QMap<QString, QVector<DataTransaction>> m_queue;

    CommisionInfoCallback m_commisionInfoCallback;
private:
    const QString FILE_NAME = "DapTrQueue.bin";
    const QString MEMPOOL_CHECK_COMMAND = "MempoolCheckCommand";

    const int TIMEOUT_TRANSACTION = 3600000;
    const int TIMEOUT_REQUEST = 10000;
};


