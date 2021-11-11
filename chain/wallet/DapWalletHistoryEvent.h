#ifndef DAPWALLETHISTORYEVENT_H
#define DAPWALLETHISTORYEVENT_H

#include <QObject>
#include <QString>
#include <QDataStream>

class DapWalletHistoryEvent : public QObject
{
    Q_OBJECT

    QString m_sWallet;

    QString m_sNetwork;
    /// Token name.
    QString m_sName;
    /// Token balance.
    QString  m_sStatus;

    double  m_dAmount {0.0};

    QString m_sDate;

    qint64 m_SecsSinceEpoch;

public:
    explicit DapWalletHistoryEvent(QObject *parent = nullptr);
    DapWalletHistoryEvent(const DapWalletHistoryEvent& aHistoryEvent);
    DapWalletHistoryEvent& operator=(const DapWalletHistoryEvent& aHistoryEvent);
    bool operator==(const DapWalletHistoryEvent& aHistoryEvent) const;

    Q_PROPERTY(QString Wallet MEMBER m_sWallet READ getWallet WRITE setWallet NOTIFY walletChanged)
    Q_PROPERTY(QString Network MEMBER m_sNetwork READ getNetwork WRITE setNetwork NOTIFY networkChanged)
    Q_PROPERTY(QString Name MEMBER m_sName READ getName WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(double Amount MEMBER m_dAmount READ getAmount WRITE setAmount NOTIFY amountChanged)
    Q_PROPERTY(QString Status MEMBER m_sName READ getStatus WRITE setStatus NOTIFY statusChanged)
    Q_PROPERTY(QString Date MEMBER m_sDate READ getDate WRITE setDate NOTIFY dateChanged)
    Q_PROPERTY(qint64 SecsSinceEpoch MEMBER m_SecsSinceEpoch READ getSecsSinceEpoch WRITE setSecsSinceEpoch NOTIFY secsSinceEpochChanged)

    friend QDataStream& operator << (QDataStream& aOut, const DapWalletHistoryEvent& aHistoryEvent);
    friend QDataStream& operator >> (QDataStream& aOut, DapWalletHistoryEvent& aHistoryEvent);

signals:
    void walletChanged(const QString& asWallet);
    void networkChanged(const QString& asNetwork);
    void nameChanged(const QString& asName);
    void amountChanged(const double& adAmount);
    void statusChanged(const QString& asStatus);
    void dateChanged(const QString& asDate);
    void secsSinceEpochChanged(qint64 aSecsSinceEpoch);

public slots:
    QString getWallet() const;
    void setWallet(const QString &sWallet);
    QString getNetwork() const;
    void setNetwork(const QString &sNetwork);
    QString getName() const;
    void setName(const QString &sName);
    double getAmount() const;
    void setAmount(double dAmount);
    QString getStatus() const;
    void setStatus(const QString &sStatus);
    QString getDate() const;
    void setDate(const QString &sDate);
    qint64 getSecsSinceEpoch() const;
    void setSecsSinceEpoch(qint64 iSecsSinceEpoch);
};

#endif // DAPWALLETHISTORYEVENT_H
