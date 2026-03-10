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

public:
    enum class RemovalReason: quint8
    {
        Unknown = 0,
        NoHash,
        InvalidHash,
        CreationFailed,
        ManualRequest,
        InsufficientFunds,
        LedgerCleanup,
        Timeout,
        MempoolLeft
    };

    struct DataTransaction
    {
        QString nameCommand = "";
        QString hash = "";
        QString queueHash = "";
        qint64 time = 0;
        bool isRequest = false;
        QVariantMap paramCommand = {};
    };

    struct RemovedTransaction
    {
        QString nameCommand = "";
        QString hash = "";
        QString queueHash = "";
        qint64 time = 0;
        qint64 removedAt = 0;
        RemovalReason reason = RemovalReason::Unknown;
    };

private:
    DapTransactionQueueController(QObject *parent = nullptr);
    ~DapTransactionQueueController();
    static DapTransactionQueueController* s_instance;
public:

                        //  walletAddr     command and etc.
    using QueueStack = QMap<QString, QVector<DataTransaction>>;
    using RemovedHistory = QMap<QString, QVector<RemovedTransaction>>;

    static DapTransactionQueueController* getTransactionController();
    static void deleteTransactionController();

    bool isReady(const QString& walletAddr);
    void addTransactionHash(const QString& walletAddr, const QString& hash);
    void addNewTransaction(const QString& nameCommand, const QVariantMap &paramCommand, const QString& walletAddr, const QString &hash ="", const QString &queueHash = "", bool signalUpdate = false);

    void clearCurrentTransaction(const QString& walletAddr, RemovalReason reason = RemovalReason::Unknown);

    void addCommandWithoutInfoWallet(const QString& commandName);

    QJsonObject tryRemoveTransactions(const QVariant &transactions);

    const QueueStack& getQueue() const {return m_queue;}
    const RemovedHistory& getRemovedHistory() const {return m_removedHistory;}
    static QString removalReasonToString(RemovalReason reason);
    static int removalReasonToCode(RemovalReason reason);
    QJsonArray getHistoryInfo(const QString& addr);
    QVector<Command::QueueInfoConteiner> getTransactionsInfo(const QString& addr);

    void setPathToSaves(const QString& path);
signals:

    void queueUpdated(const QString& addr);
public slots:
    void transactionDataReceived(const QVariant& requestData);
    void walletInfoReceived(const QVariant& requestData);

    void updateInfoTransaction(const QString& walletAddr, const QString& hash, const QString& ladgerTs);
    void onInit();

    void createTransactionRespond(const QVariant& rcvData);
private slots:
    void updateInfoHash();
    void createTransaction(const QString &walletAddr);
private:
    void tryStartTransactions();
    void saveToFile();
    void loadFromFile();
    void saveRemovedHistory();
    void loadRemovedHistory();

    QJsonDocument getJsonQueue() const;
    void queueFromJson(const QJsonDocument& document);
    QJsonDocument getRemovedHistoryJson() const;
    void removedHistoryFromJson(const QJsonDocument& document);
    bool pruneRemovedHistory();
    void recordRemovedTransaction(const QString& walletAddr, const DataTransaction& transaction, RemovalReason reason);
    void tryUpdateInfo(const QString& addr = "");

    bool isCurrentTransaction(const QString& walletAddr, const QString &hash) const;
private:
    QTimer *m_requestTimer;
    QMutex m_mutex;
    QString m_pathToSave = "";
    QStringList m_notChangeWalletInfoList;

    QueueStack m_queue;
    RemovedHistory m_removedHistory;

    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(0x[a-fA-F0-9])");

    const QString FILE_NAME = "DapTrQueue.bin";
    const QString REMOVED_FILE_NAME = "DapTrQueueRemoved.bin";
    const QString MEMPOOL_CHECK_COMMAND = "MempoolCheckCommand";

    const qint64 TIMEOUT_TRANSACTION = 3600;  // 1 hour in seconds (was ms, caused unit mismatch)
    const int TIMEOUT_REQUEST = 5000;
    const qint64 REMOVED_HISTORY_RETENTION_SECS = 7 * 24 * 3600;
};


