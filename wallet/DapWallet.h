#ifndef DAPWALLET_H
#define DAPWALLET_H

#include <QObject>
#include <QString>
#include <QList>
#include <QIODevice>
#include <QDataStream>
//#include <QQmlEngine>

#include "DapWalletToken.h"
#include "models/DapWalletBalanceModel.h"

class DapWallet : public QObject
{
    Q_OBJECT

public:
    Q_INVOKABLE explicit DapWallet(QObject * parent = nullptr);
    Q_INVOKABLE explicit DapWallet(const QString& a_name, QObject * parent = nullptr);
    Q_INVOKABLE DapWallet(const DapWallet& aWallet);
    Q_INVOKABLE DapWallet& operator=(const DapWallet& aToken);


    Q_PROPERTY(QString Name MEMBER m_sName READ getName WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(QString Status MEMBER m_sStatus READ getStatus WRITE setStatus NOTIFY statusChanged)
    Q_PROPERTY(QString Icon MEMBER m_sIcon READ getIcon WRITE setIcon NOTIFY iconChanged)
    Q_PROPERTY(QString Address MEMBER m_sAddress READ getAddress NOTIFY addressChanged)
    Q_PROPERTY(QStringList Networks MEMBER m_aNetworks READ getNetworks NOTIFY networksChanged)
    Q_PROPERTY(QList<QObject*> Tokens READ getTokens NOTIFY tokensChanged)

    Q_PROPERTY(DapWalletBalanceModel* balanceModel READ getBalanceModel CONSTANT)


    friend QDataStream& operator << (QDataStream& aOut, const DapWallet& aToken);
    friend QDataStream& operator >> (QDataStream& aOut, DapWallet& aToken);
    friend bool operator == (const DapWallet &aWalletFirst, const DapWallet &aWalletSecond);

    static DapWallet fromVariant(const QVariant& aWallet);

    void setBalance(QMap<const DapNetwork *, QMap<const DapToken *, balance_t> > a_balanceMap);

    DapWalletBalanceModel *getBalanceModel() const;
    
signals:
    void nameChanged(const QString& asName);
    void iconChanged(const QString &asIcon);
    void addressChanged(const QString& asAddress);
    void networkAdded(const QString& asNetwork);
    void networksChanged(const QStringList& asNetworks);
    void tokensChanged(const QList<QObject*> asTokens);
    void tokenAdded(const DapWalletToken& asNetwork);
    void statusChanged(const QString& asStatus);

public slots:
    QString getName() const;
    void setName(const QString &asName);
    QString getStatus() const;
    void setStatus(const QString &asStatus);
    QString getIcon() const;
    void setIcon(const QString &sIcon);
    void addNetwork(const QString& asNetwork);
    QStringList getNetworks() const;
    Q_INVOKABLE void setAddress(const QString& asNetwork);
    QString getAddress() const;
    void addAddress(const QString& asNetwork, const QString &aiAddress);
    void addChains(const QString& asNetwork, const QStringList &aiChains);
    Q_INVOKABLE QString findAddress(const QString &asNetwork) const;
    Q_INVOKABLE QStringList getChains(const QString &asNetwork) const;
    QMap<QString, QString> getAddresses() const;
    void addToken(DapWalletToken *asToken);
    Q_INVOKABLE QList<DapWalletToken*> findTokens(const QString& asNetwork);
    Q_INVOKABLE QList<QObject*> getTokens() const;

private:
    DapWalletBalanceModel* m_balanceModel;

    QString         m_sName;
    QString         m_sStatus;
    QString         m_sIcon;
    QString         m_sAddress;
    QStringList     m_aNetworks;
    QMap<QString, QString>   m_aAddresses;
    QMap<QString, QStringList>   m_aChains;
    mutable QList<DapWalletToken*>   m_aTokens;
};

Q_DECLARE_METATYPE(DapWallet)


#endif // DAPWALLET_H
