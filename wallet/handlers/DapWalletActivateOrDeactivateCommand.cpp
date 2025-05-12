#include "DapWalletActivateOrDeactivateCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Wallet/DapWalletAcitiveDeactiveRequest.h"

DapWalletActivateOrDeactivateCommand::DapWalletActivateOrDeactivateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapWalletActivateOrDeactivateCommand::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient]";
    QVariantMap mapArgs = args.toMap();
    QString target = mapArgs[Dap::CommandParamKeys::COMMAND_KEY].toString();


    bool isNodeWallet = mapArgs[Dap::KeysParam::IS_NODE_WALLET].toBool();

    QJsonObject resultObj;

    if(!isNodeWallet)
    {
        QString path = mapArgs[Dap::KeysParam::WALLET_PATH].toString();
        QString name   = mapArgs[Dap::KeysParam::WALLET_NAME].toString();
        QString pass   = mapArgs[Dap::JsonKeys::PASSWORD].toString();
        QString ttl    = mapArgs[Dap::JsonKeys::TTL].toString();

        auto result = DapWalletInterface::activateOrDeactivateWallet(name, path, target, ttl, pass).toString();

        if((target == "activate"   && result == "activated") ||
           (target == "deactivate" && result == "deactivated"))
        {
            resultObj.insert("success",QJsonValue(true));
            resultObj.insert("message",QJsonValue(QString("Wallet " + result)));
            resultObj.insert("cmd",QJsonValue(target));
        }
        else
        {
            resultObj.insert("success",QJsonValue(false));
            resultObj.insert("message",QJsonValue(result));
            resultObj.insert("cmd",QJsonValue(target));
        }
    }
    else
    {
        auto resultJson = DapWalletAcitiveDeactiveRequest().requestToNode(args.toMap());
        auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapWalletActivateOrDeactivateCommand");

        auto result = resultStruct.result;

        auto defaultError = [&resultObj, &result, target, this]() -> QVariant
        {
            resultObj.insert("success",QJsonValue(false));
            resultObj.insert("message",QJsonValue(result));
            resultObj.insert("cmd",QJsonValue(target));
            QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
            return resultDoc.toJson();
        };


        if(result.isNull())
        {
            qWarning() << "[DapWalletActivateOrDeactivateCommand] The result block is empty, possibly an error.";
            return defaultError();
        }

        QJsonArray level1 = result.toArray();

        if(level1.isEmpty())
        {
            qWarning() << "[DapWalletActivateOrDeactivateCommand] The data attachment level has probably been changed.";
            return defaultError();
        }
        QJsonArray level2 = level1[0].toArray();

        if(level2.isEmpty())
        {
            qWarning() << "[DapWalletActivateOrDeactivateCommand] The data attachment level has probably been changed.";
            return defaultError();
        }
        QJsonObject objectData = level2[0].toObject();
        if(objectData.contains("errors"))
        {
            resultObj.insert("success",QJsonValue(false));
            resultObj.insert("message",QJsonValue("Invalid password"));
            resultObj.insert("cmd",QJsonValue(target));
        }
        else if(!objectData.contains("protection"))
        {
            return defaultError();
        }
        else
        {
            QString protection = objectData.value("protection").toString();
            if(protection == "is deactivated")
            {
                resultObj.insert("success",QJsonValue(true));
                resultObj.insert("message",QJsonValue("Wallet deactivated"));
                resultObj.insert("cmd",QJsonValue(target));
            }
            else
            {
                resultObj.insert("success",QJsonValue(true));
                resultObj.insert("message",QJsonValue("Wallet activated"));
                resultObj.insert("cmd",QJsonValue(target));
            }
        }
    }

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapWalletActivateOrDeactivateCommand> reg("DapWalletActivateOrDeactivateCommand");
