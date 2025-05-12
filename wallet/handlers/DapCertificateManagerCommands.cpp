#include "DapCertificateManagerCommands.h"

#include <QJsonDocument>
#include <QDir>
#include <QJsonObject>
#include "CertificateManager/DapCertificateOperation.h"

#include "DapPathDefines.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapCertificateManagerCommands::DapCertificateManagerCommands(const QString &asServicename, QObject *parent
                                                             , const QString &asCliPath, const QString &asToolPath)
    : DapAbstractCommand(asServicename, parent, asCliPath, asToolPath)
{

}


//    result = {
//                  command: <enumcommand>
//                  status: "OK" | "FAIL",
//                  errorMessage: "",            //optional when error
//                  data: ...                    //empty or object or array
//             }

QVariant DapCertificateManagerCommands::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    int command(0);

    if(isWeb3)
    {
        if(!paramsMap.contains(Dap::KeysParam::WEB3_METHOD))
        {
            qWarning() << "[DapCertificateManagerCommands] the instruction id is not specified";
        }
        else
        {
            QString method = paramsMap.value(Dap::KeysParam::WEB3_METHOD).toString();
            command = method == "CreateCertificate" ? 2 : 9;
        }
    }
    else
    {
        if(!paramsMap.contains(Dap::KeysParam::CERT_COMAND_NAMBER))
        {
            qWarning() << "[DapCertificateManagerCommands] the instruction id is not specified";
        }
        else
        {
            command = paramsMap.value(Dap::KeysParam::CERT_COMAND_NAMBER).toInt();
        }
    }
    qDebug() << "respondToClient, " << DapCertificateCommands::instance()->commandToString(
                    DapCertificateCommands::Commands(command));

    if(nodeUrl != Dap::NodeMode::LOCAL_MODE)
    {
        QJsonObject failObj {
            { "command", DapCertificateCommands::UnknownCommand }
            , { "status", "FAIL" }
            , { "errorMessage", "There is no way to work with certificates in remote node mode." }
        };

        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    if (!command) {
        qCritical() << "command not responsed";

        QJsonObject failObj {
            { "command", DapCertificateCommands::UnknownCommand }
            , { "status", "FAIL" }
            , { "errorMessage", "command not responsed" }
        };

        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    };


    QString status = DapCertificateCommands::statusOK();
    QString errorMessage;
    QVariant result;

    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString newCertName = paramsMap.value(Dap::KeysParam::CERT_NAME_NEW).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    QString certSign = paramsMap.value(Dap::KeysParam::SIGN_CERT).toString();
    QString categorCert = paramsMap.value(Dap::KeysParam::CATEGORY_CERT).toString();

    switch (command) {
        case DapCertificateCommands::GetSertificateList:
            result = DapCertificateOperation::getCertificateList(status, errorMessage);
            break;
        case DapCertificateCommands::CreateCertificate: {
                QVariantMap createMap = paramsMap;
                auto toRemoveValue = [&createMap](const QString& key){if(createMap.contains(key)) createMap.remove(key);};
                toRemoveValue(Dap::KeysParam::WEB3);
                toRemoveValue(Dap::KeysParam::CERT_NAME);
                toRemoveValue(Dap::KeysParam::PATH_CERT);
                toRemoveValue(Dap::KeysParam::SIGN_CERT);
                toRemoveValue(Dap::KeysParam::CATEGORY_CERT);
                result = DapCertificateOperation::createCertificate(certName, certSign, createMap
                                                                    , status, errorMessage, "");
            }
            break;
        case DapCertificateCommands::MoveCertificate:
            result = DapCertificateOperation::moveCertificate(certName, certPath, Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR, status, errorMessage);
            break;
        case DapCertificateCommands::DumpCertifiacate:
        {
            QString path;
            if(!categorCert.isEmpty())
            {
                if(categorCert == Dap::CategoryCert::PRIVATE)
                {
                    path = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR + "/" + certName + ".dcert";
                }
                else if(categorCert == Dap::CategoryCert::USER_CERT)
                {
                    path = certPath;
                }
                else
                {
                    path = Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR + "/" + certName + ".dcert";
                }
            }
            else
            {
                path = certPath;
            }

            path = QDir::toNativeSeparators(path);
            result = DapCertificateOperation::dumpCertificateFile(certName, path, status, errorMessage);   //this cliPath to tools_path
        }
            break;
        case DapCertificateCommands::ImportCertificate:
            //TODO
            break;
        case DapCertificateCommands::ExportPublicCertificateToFile:
            result = DapCertificateOperation::exportPublicCertificateToFile(certName, newCertName, status, errorMessage, "");
            break;
        case DapCertificateCommands::AddSignatureToCertificate:
            //TODO
            break;
        case DapCertificateCommands::DeleteCertificate:
            result = DapCertificateOperation::deleteCertificate(certPath, status, errorMessage);
            break;
        case DapCertificateCommands::UpdateCertificateList:
            //вообще команда только для клиента, если произошел запрос к сервисы то выполняем тоже что и при получении списка
            result = DapCertificateOperation::getCertificateList(status, errorMessage);
            break;
        case DapCertificateCommands::PkeyShow:
            result = DapCertificateOperation::pkeyShow(certName, status, errorMessage, "");
            break;
        default:
            command = command < DapCertificateCommands::UnknownCommand && command > DapCertificateCommands::UpdateCertificateList
                      ? DapCertificateCommands::UnknownCommand : command;
            break;
    }

    QJsonObject resultObj;
    if(isWeb3)
    {
        if(command == DapCertificateCommands::CreateCertificate)
        {
            // categoryCert
            QString newCertName;
            if(errorMessage.isEmpty() && categorCert == Dap::CategoryCert::PUBLIC)
            {
                newCertName = certName + "_public";
                result = DapCertificateOperation::exportPublicCertificateToFile(certName, newCertName, status, errorMessage, "");
            }

            if(errorMessage.isEmpty())
            {
                QJsonObject data;
                data.insert("name", certName);
                data.insert("type", certSign);
                if(categorCert == Dap::CategoryCert::PUBLIC)
                    data.insert("public_name", newCertName);
                resultObj.insert(RESULT_KEY, data);
            }
        }
        else if(command == DapCertificateCommands::UpdateCertificateList)
        {
            if(errorMessage.isEmpty())
            {
                // categoryCert
                int accessKeyType = -1;
                if(categorCert == "public")
                    accessKeyType = 0;
                else if(categorCert == "private")
                    accessKeyType = 1;

                QJsonArray resultArr = result.toJsonArray();
                QJsonArray data;
                QJsonObject item;

                for(int i=0; i<resultArr.count(); ++i)
                {
                    item = resultArr[i].toObject();
                    if(accessKeyType >= 0)
                    {
                        if(item["accessKeyType"].toInt() != accessKeyType) continue;
                    }
                    data.append(item["completeBaseName"].toString());
                }
                resultObj.insert(RESULT_KEY, data);
            }
        }

        if(!errorMessage.isEmpty())
            resultObj.insert(ERROR_KEY, errorMessage);
        addWeb3Result(resultObj, args);
    }
    else
    {
        QJsonObject resultOK {
            { "command", command }
            , { "status", status }
            , { "errorMessage", errorMessage }
            , { "data", QJsonValue::fromVariant(result) }
        };

        resultObj.insert(RESULT_KEY, resultOK);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCertificateManagerCommands> reg("DapCertificateManagerCommands");
