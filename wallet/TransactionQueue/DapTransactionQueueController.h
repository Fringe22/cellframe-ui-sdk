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
#include "../handlers/DapCommandList.h"

class DapTransactionQueueController: public QObject
{
    Q_OBJECT

    struct DataTransaction
    {
        QString nameCommand = "";
        QString hash = "";
        QString queueHash = "";
        qint64 time = 0;
        bool isRequest = false;
        QVariantMap paramCommand = {};
    };

    DapTransactionQueueController(QObject *parent = nullptr);
    ~DapTransactionQueueController();
    static DapTransactionQueueController* s_instance;
public:

                        //  walletAddr     command and etc.
    using QueueStack = QMap<QString, QVector<DataTransaction>>;

    static DapTransactionQueueController* getTransactionController();
    static void deleteTransactionController();

    bool isReady(const QString& walletAddr);
    void addTransactionHash(const QString& walletAddr, const QString& hash);
    void addNewTransaction(const QString& nameCommand, const QVariantMap &paramCommand, const QString& walletAddr, const QString &hash ="", const QString &queueHash = "");

    void clearCurrentTransaction(const QString& walletAddr);


    void addCommandWithoutInfoWallet(const QString& commandName);

    QJsonObject tryRemoveTransactions(const QVariant &transactions);

    const QueueStack& getQueue() const {return m_queue;}
signals:
    void toCreateTransaction(const QString& nameCommand, const QVariantMap& paramCommand);
    ///                         networkName, hash
    void toGetTransactionData(const QVariant& args);
    ///                     walletName, networkName
    void toGetWalletInfo(const QVariant& args);
    ///
    void updateInfoForWallets(const QVariant& data);

    void updateHistoryForWallet(const QVariant& data);
    void newTransactionAdded(const QVariant& data);
public slots:
    void transactionDataReceived(const QVariant& requestData);
    void walletInfoReceived(const QVariant& requestData);

    void updateInfoTransaction(const QVariant& requestData);
    void onInit();
private slots:
    void updateInfoHash();
    void createTransaction(const QString &walletAddr);
private:
    void tryStartTransactions();
    void saveToFile();
    void loadFromFile();

    QJsonDocument getJsonQueue();
    void queueFromJson(const QJsonDocument& document);
    void tryUpdateInfo();
    void updateWalletsInfo();
    void updateHistoryInfo();

    bool isCurrentTransaction(const QString& walletAddr, const QString &hash) const;
private:
    QTimer *m_requestTimer;
    QMutex m_mutex;

    QStringList m_notChangeWalletInfoList;

    QueueStack m_queue;

    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(0x[a-fA-F0-9])");

    const QString FILE_NAME = "DapTrQueue.bin";
    const QString MEMPOOL_CHECK_COMMAND = "MempoolCheckCommand";

    const int TIMEOUT_TRANSACTION = 3600000;
    const int TIMEOUT_REQUEST = 5000;
};


