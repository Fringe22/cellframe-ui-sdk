#include "DapVersionController.h"
#include "DapPathDefines.h"

#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapVersionResponse.h"
#include "httplib.h"
using namespace httplib;

const QString DapVersionController::LAST_VERSION = "lastVersion";
const QString DapVersionController::HAS_UPDATE = "hasUpdate";
const QString DapVersionController::MESSAGE = "message";
const QString DapVersionController::URL = "url";

DapVersionController::DapVersionController(const QString &asServicename, QObject *parent, const QString &cliPath)
    : DapAbstractCommand(asServicename, parent, cliPath)
{
    QString os_name;
#ifdef Q_OS_WIN
    os_name = "windows";
#elif defined Q_OS_LINUX
    os_name = "linux";
#elif defined Q_OS_MAC
    os_name = "macos";
#elif defined Q_OS_ANDROID
    os_name = "android";
#endif

    m_urlPath = QString("https://pub.cellframe.net/%1/%2/master/latest-amd64").arg(os_name, DAP_BRAND_LO);

    //    qDebug() << "[Test_build] [DapVersionController] manager init";

    //fisrt init
    (void)QtConcurrent::run([this]() {
        checkUpdate();
    });
}

DapVersionController::~DapVersionController()
{
}

QVariant DapVersionController::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    bool isWeb3 = paramsMap.contains(WEB3_KEY);
    QJsonObject data;
    QJsonObject resultObj;
    QString errorMsg = "";

    if(isWeb3)
    {
        QString nodeVersion = DapVersionResponse().getVersion(paramsMap);
        if(nodeVersion.isEmpty())
            resultObj.insert(ERROR_KEY, "Error. Can't get version of node");

        data.insert("cellframe-wallet", DAP_VERSION);
        data.insert("cellframe-node", nodeVersion);

        resultObj.insert(RESULT_KEY, data);
        addWeb3Result(resultObj, args);
    }
    else
    {
        QString typVersion = paramsMap.value(Dap::KeysParam::TYPE).toString();
        if(typVersion.isEmpty())
        {
            typVersion = Dap::TypeVersionKeys::NODE_VERSION;
        }

        if(typVersion == Dap::TypeVersionKeys::GUI_VERSION)
        {
            QEventLoop loop;
            QString error;

            checkUpdateAsync([&](const QString &result) {
                error = result;
                loop.quit();
            });
            loop.exec();

            if(error.isEmpty())
            {
                data.insert(LAST_VERSION,QJsonValue(m_numberVersion));
                data.insert(HAS_UPDATE,QJsonValue(s_hasUpdate));
                data.insert(MESSAGE,QJsonValue("Reply version"));
                data.insert(URL,QJsonValue(QString(m_urlPath + "../" + m_lastVersion)));
            }
            else
            {
                errorMsg = "Error. " + error;
                data.insert(MESSAGE,QJsonValue(errorMsg));
            }
        }
        else if(typVersion == Dap::TypeVersionKeys::NODE_VERSION)
        {
            QString nodeVersion = DapVersionResponse().getVersion(paramsMap);

            if(nodeVersion.isEmpty())
                errorMsg = "Error. Can't get version of node";

            if(!errorMsg.isEmpty())
            {
                data.insert(MESSAGE,QJsonValue(errorMsg));
            }
            else
            {
                data.insert(LAST_VERSION,QJsonValue(nodeVersion));
                data.insert(MESSAGE,QJsonValue("Reply node version"));
            }
        }

        if(!errorMsg.isEmpty())
            resultObj.insert(ERROR_KEY, errorMsg);
        resultObj.insert(RESULT_KEY, data);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

void DapVersionController::checkUpdateAsync(Callback callback)
{
    (void)QtConcurrent::run([this, callback]() {
        QString result = checkUpdate();
        if (callback) {
            callback(result);
        }
    });
}

QString DapVersionController::checkUpdate()
{
    httplib::Client cli("https://pub.cellframe.net");
    cli.enable_server_certificate_verification(false); //Disable ssl verify

    auto res = cli.Get("/linux/cellframe-wallet/master/latest-amd64");

    if (!res)
    {
        return "Error: " + QString::fromStdString(httplib::to_string(res.error()));
    }
    else if (res->status != httplib::StatusCode::OK_200 &&
             res->status != httplib::StatusCode::MovedPermanently_301)
    {
        return QString("Bad status code: %1").arg(res->status);
    }
    else if (!res->has_header("Location"))
    {
        return "Error: 'Location' header is missing";
    }
    else
    {
        QString location = QString::fromStdString(res->get_header_value("Location"));
        QRegularExpression rw(R"([^/]+\.(deb|rpm|tar\.gz|zip|exe|AppImage|pkg|dmg|apk)$)");

        QRegularExpressionMatch match = rw.match(location);
        if (match.hasMatch())
        {
            m_lastVersion = match.captured(0);
            s_hasUpdate = compareVersion();
            return "";
        }
        else
        {
            return "Invalid version format";
        }
    }

}

bool DapVersionController::compareVersion()
{
    QString currVersion = DAP_VERSION;

    m_numberVersion = m_lastVersion.split("_").at(1).split("_").at(0);
    QStringList ver = m_numberVersion.split(".");
    m_numberVersion.replace(m_numberVersion.lastIndexOf('.'), 1, '-');

    //Test operator >
    //    return s_numberVersion > currVersion ? true : false;
    //    int res = QString::compare(s_numberVersion, currVersion);

    int lastMaj = ver[0].toInt();
    int currMaj = currVersion.split(".").at(0).toInt();

    int lastMin = ver[1].toInt();
    int currMin = currVersion.split(".").at(1).split("-").at(0).toInt();

    int lastPat = ver[2].toInt();
    int currPat = currVersion.split(".").at(1).split("-").at(1).toInt();

    qDebug()<<"Last " << lastMaj << "." << lastMin << "-" <<lastPat << " ---- " <<
        "Curr " << currMaj << "." << currMin << "-" <<currPat;

    if(lastMaj > currMaj)
        return true;
    else if(lastMaj < currMaj)
        return false;

    if(lastMin > currMin)
        return true;
    else if(lastMin < currMin)
        return false;

    if(lastPat > currPat)
        return true;
    else if(lastPat < currPat)
        return false;

    return false;
}

static DapWorkerAutoRegistrar<DapVersionController> reg("DapVersionController");
