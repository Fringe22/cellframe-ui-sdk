#ifndef DAPCOMMANDLIST_H
#define DAPCOMMANDLIST_H
#include <QString>
#include <QDebug>
#include <QProcess>
#include <QObject>
#include <QMap>
#include <QJsonValue>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QDateTime>
#include <QPair>

#include <QIODevice>
#include <QLocalSocket>
#include <QTcpSocket>
#include "CommandType.h"
#include "CommandKeys.h"
#include "Requests/DapRequestBase.h"
#include <filesystem>


namespace Dap {
    template<typename T>
    void getValue(T& data, const QString& str)
    {
        auto tmpList = str.split(":");
        if(tmpList.size() != 2)
        {
            return;
        }

        QString head = tmpList[0].trimmed();
        if(!data.respontStruct.contains(head))
        {
            return;
        }
        *(data.respontStruct[head]) = tmpList[1].trimmed();
    }

    enum RequestType
    {
        CLI = 0,
        JSON
    };

    const QString RESULT_TEXT_JSON = "result";
    const QString ERROR_TEXT_JSON = "errors";
}

class DapCommandList:public DapRequestBase
{
public:
    DapCommandList(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parmas) override {return QVariant();}

    QVariant createJsonTransaction(const QVariant &args);
    QVariant getXchangeHistory(const QVariant &args);
    QVariant getXchangeList(const QVariant &args);
    QVariant mempoolProcess(const QVariant &args);
    QVariant networkGoTo(const QVariant &args);
    QVariant networkSingleSync(const QString &net);
    QVariant removeChainsOrGdb(const QVariant &args);
    QVariant runCmd(const QVariant &args);
    QVariant tokenDecl(const QVariant &args);
    QVariant tokenEmission(const QVariant &args);
    QString getVersion(const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
    QVariant nodeDumpCommand(const QString &net);
    QVariant nodeListCommand(const QString &net);
    QVariant walletActivateOrDeactivate(const QVariant &args);
    QVariant xchangeOrderCreate(const QVariant &args);
    QVariant txCondCreate(const QVariant &args);
    QVariant stakeLockHold(const QVariant &args);
    QVariant stakeLockTake(const QVariant &args);
    QVariant historyInfoByHash(const QVariant &args);
    QVariant xchangeOrderPurchase(const QVariant &args);
    QVariant xchangeOrderRemove(const QVariant &args);
    QVariant getMempoolHashInfo(const QVariant &args);
    QVariant createVPNOrder(const QVariant &args);
    QVariant createStakeOrder(const QVariant &args);
    QVariant createOrderStaker(const QVariant &args);
    QVariant createOrderValidator(const QVariant &args);
    QVariant getListKeysCommand(const QString &net, const QString &nodeMode);
    QVariant getListChains();
    QVariant addNodeCommand(const QVariant &args);
    QVariant delNode(const QVariant &args);
    QVariant votingCreate(const QVariant &args);
    QVariant votingVote(const QVariant &args);
    QVariant votingList(const QVariant &args);
    QVariant votingDump(const QVariant &args);

    QString getError(const QJsonValue &json);

    void restartNode();   
    bool testJsonBlock(bool expression, const QString& message, const QString& commentForLog);

    static bool getParamForPairList(const QStringList &list, const QString &paramName, QString& param);
    static QString getNodeMode(const QVariant &params);
private:
    QVariant requestToNode(const QString &, Dap::RequestType type, const QString &nodeMode = Dap::NodeMode::LOCAL_MODE);
};

#endif // DAPCOMMANDLIST_H
