#include "DapCheckUrlByHttplib.h"
#include "handlers/Factory/DapWorkerFactory.h"

#include "httplib.h"
using namespace httplib;

#define DEBUG qDebug() << "[DapCheckUrlByHttplib] "
#define WARNING qWarning() << "[DapCheckUrlByHttplib] "

DapCheckUrlByHttplib::DapCheckUrlByHttplib(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapCheckUrlByHttplib::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    QString domainName = paramsMap.value(Dap::KeysParam::DOMAIN_NAME).toString();
    QString htttpPath = paramsMap.value(Dap::KeysParam::PATH).toString();

    auto getError = [](const QString& errorMessage) -> QVariant
    {
        QJsonObject mainObject;
        mainObject.insert(Dap::JsonKeys::ERROR_KEY, QJsonObject{{Dap::JsonKeys::MESSAGE, errorMessage}});
        WARNING << errorMessage;
        QJsonDocument resultDoc;

        resultDoc.setObject(mainObject);
        return resultDoc.toJson();
    };

    if(domainName.isEmpty())return getError("The domain name is not specified");

    httplib::Client cli(domainName.toStdString());
    cli.enable_server_certificate_verification(false); //Disable ssl verify

    auto res = cli.Get(htttpPath.toStdString());
    QJsonObject resultObject;
    if (!res) return getError("Error: " + QString::fromStdString(httplib::to_string(res.error())));
    else if (res->status != httplib::StatusCode::OK_200 &&
             res->status != httplib::StatusCode::MovedPermanently_301)
    {
        return getError(QString("Bad status code: %1").arg(res->status));
    }
    else if (!res->has_header("Location"))
    {
        return getError("Error: 'Location' header is missing");
    }
    else
    {
        QString location = QString::fromStdString(res->get_header_value("Location"));
        QRegularExpression rw(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk)$)");

        QRegularExpressionMatch match = rw.match(location);
        if (match.hasMatch())
        {
            resultObject.insert(Dap::JsonKeys::LAST_VERSION, match.captured(0));
        }
        else
        {
            return getError("Invalid version format");
        }
    }
    QJsonObject mainObject;
    QJsonDocument resultDoc;
    mainObject.insert(Dap::JsonKeys::RESULT_KEY, resultObject);
    resultDoc.setObject(mainObject);
    return resultDoc.toJson();
}
