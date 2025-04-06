#ifndef DAPSERVICECONTROLLERBASE_H
#define DAPSERVICECONTROLLERBASE_H

#include <QObject>
#include <QGenericArgument>

#include <QVector>
#include <algorithm>
#include <QDataStream>
#include <QJsonDocument>
#include <QThread>
#include <QtConcurrent/QtConcurrent>

class DapDataManager;
class DapNotifyController;

class DapServiceControllerBase : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(DapServiceControllerBase)

public:
    DapServiceControllerBase(QObject *apParent = nullptr) : QObject(apParent) {}
    virtual DapDataManager* getDataManager() const  = 0;
    virtual DapNotifyController* getNotifyController() const = 0;
    virtual void requestToService(const QString& asServiceName, const QVariant &args = QVariant()) = 0;
    virtual const QString& getNodeUrl() const = 0;
signals:
    void rcvFee(const QVariant& rcvData);
    void sigUpdateData();
    void networksListReceived(const QVariant& networksList);
    void networkStatesListReceived(const QVariant& networksStateList);

    void rcvTxCreated(const QVariant& rcvData);
    void listWalletsAppReceived(const QVariant& walletsList);
    void listWalletsNodeReceived(const QVariant& walletsList);
    void walletReceived(const QVariant& wallet);
    void walletAddressReceived(const QVariant& walletAddresses);


};

#endif // DAPSERVICECONTROLLER_H
