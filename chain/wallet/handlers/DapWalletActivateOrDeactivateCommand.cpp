#include "DapWalletActivateOrDeactivateCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
DapWalletActivateOrDeactivateCommand::DapWalletActivateOrDeactivateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapWalletActivateOrDeactivateCommand::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient]";
    QStringList params = args.toStringList();

    QJsonObject resultObj;

    auto request = cmdList->getJsonResult(cmdList->walletActivateOrDeactivate(args),"walletActivateOrDeactivate");

    bool status = false;
    QString message;
    QString error = request.error.toString();
    if(error.isEmpty())
    {
        if(cmdList->testJsonBlock(request.result.isNull(), "the result block was not found", this->getName()))
        {
            auto tmpArray = request.result.toArray();

            if(!cmdList->testJsonBlock(tmpArray.isEmpty(), "the array is empty", this->getName())) error = "result is not an array";
            else
            {
                auto tmpArray2 = tmpArray[0].toArray();

                if(!cmdList->testJsonBlock(tmpArray2.isEmpty(), "the array inside array is empty", this->getName())) error = "result is not an array";
                else
                {
                    QString protection = "";
                    auto tmpObject = tmpArray2[0].toObject();

                    if(!cmdList->testJsonBlock(!tmpObject.contains("protection"), "the error protection block is missing", this->getName())) error = "The output of the node has changed.";
                    else
                    {
                        protection = tmpObject["protection"].toString() ;
                    }

                    if(protection.contains("deactivated"))
                    {
                        status = true;
                        message = "Wallet deactivated";
                    }
                    else if(protection.contains("activated"))
                    {
                        status = true;
                        message = "Wallet activated";
                    }
                    else
                    {
                        message = "Status of protection not found";
                    }
                }
            }
        }
    }

    if(!error.isEmpty())
    {
        status = false;
        message = error;
    }

    resultObj.insert("success",QJsonValue(status));
    resultObj.insert("message",QJsonValue(message));
    resultObj.insert("cmd",QJsonValue(params[1]));

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}
