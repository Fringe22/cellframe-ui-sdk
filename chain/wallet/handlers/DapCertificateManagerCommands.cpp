#include "DapCertificateManagerCommands.h"

#include <QJsonDocument>
#include "CertificateManager/DapCertificateOperation.h"



DapCertificateManagerCommands::DapCertificateManagerCommands(const QString &asServicename, QObject *parent
                                                             , const QString &asCliPath, const QString &asToolPath)
    : DapAbstractCommand(asServicename, parent, asCliPath), m_sToolPath(asToolPath)
{

}


//    result = {
//                  command: <enumcommand>
//                  status: "OK" | "FAIL",
//                  errorMessage: "",            //optional when error
//                  data: ...                    //empty or object or array
//             }
//arg1 DapCertificateCommands, arg2...arg10  - аргументы для конкретной команды
QVariant DapCertificateManagerCommands::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QStringList params = args.toStringList();

    qDebug() << "respondToClient, " << DapCertificateCommands::instance()->commandToString(
                    DapCertificateCommands::Commands(params[0].toInt()));

    bool arg1ConvertSuccess = true;
    int command = params[0].toInt(&arg1ConvertSuccess);

    if (!arg1ConvertSuccess) {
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


    switch (command) {
        case DapCertificateCommands::GetSertificateList:
            result = DapCertificateOperation::getCertificateList(status, errorMessage);
            break;
        case DapCertificateCommands::CreateCertificate: {
                QVariantMap metaData = QJsonDocument::fromJson(params[3].toUtf8()).toVariant().value<QVariantMap>();
                result = DapCertificateOperation::createCertificate(params[1], params[2], metaData
                                                                    , status, errorMessage, m_sToolPath);
            }
            break;
        case DapCertificateCommands::DumpCertifiacate:
            result = DapCertificateOperation::dumpCertificateFile(params[1], params[2], status, errorMessage);   //this cliPath to tools_path
            break;
        case DapCertificateCommands::ImportCertificate:
            //TODO
            break;
        case DapCertificateCommands::ExportPublicCertificateToFile:
            result = DapCertificateOperation::exportPublicCertificateToFile(params[1], params[2], status, errorMessage, m_sToolPath);
            break;
        case DapCertificateCommands::ExportPublicCertificateToMempool:
            result = DapCertificateOperation::exportPublicCertificateToMempool(params[1], params[2], status, errorMessage, m_sCliPath);
            break;
        case DapCertificateCommands::AddSignatureToCertificate:
            //TODO
            break;
        case DapCertificateCommands::DeleteCertificate:
            result = DapCertificateOperation::deleteCertificate(params[1], status, errorMessage);
            break;
        case DapCertificateCommands::UpdateCertificateList:
            //вообще команда только для клиента, если произошел запрос к сервисы то выполняем тоже что и при получении списка
            result = DapCertificateOperation::getCertificateList(status, errorMessage);
            break;

        default:
            command = command < DapCertificateCommands::UnknownCommand && command > DapCertificateCommands::UpdateCertificateList
                      ? DapCertificateCommands::UnknownCommand : command;
            break;
    }

    QJsonObject resultOK {
            { "command", command }
            , { "status", status }
            , { "errorMessage", errorMessage }
            , { "data", QJsonValue::fromVariant(result) }
    };
    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultOK}}));
    return resultDoc.toJson();
}

void DapCertificateManagerCommands::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    emit serviceResponded(resultObj);
}

void DapCertificateManagerCommands::notifedFromService(const QVariant &args)
{
    QStringList params = args.toStringList();

    qInfo() << "DapCertificateManagerCommands::notifedFromService" << params[0] << params[1] << params[2] << params[3];


    bool arg1ConvertSuccess = true;
    int command = params[0].toInt(&arg1ConvertSuccess);

    if (!arg1ConvertSuccess) {
        qCritical() << "command not responsed";
        return ;
    }


    QString status = params[1];
    if (!(status == DapCertificateCommands::statusOK()
          || status == DapCertificateCommands::statusFAIL()))  //правильней будет валидировать статус
    {
        status = DapCertificateCommands::statusFAIL();
    }

    QString errorMessage = params[2];
    const QVariant& response = params[3];
    QVariant result;

    switch (command) {
        case DapCertificateCommands::UpdateCertificateList:
            result = response;
            break;
    }


    emit clientNotifed(QVariant(QJsonObject({
                                                { "command", command }
                                              , { "status", status }
                                              , { "errorMessage", errorMessage }
                                              , { "data", QJsonValue::fromVariant(result) }
                                            })
                                ));
}
