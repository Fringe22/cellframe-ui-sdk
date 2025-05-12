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

    s_urlPath = QString("https://pub.cellframe.net/%1/%2/master/latest-amd64").arg(os_name, DAP_BRAND_LO);

    //    qDebug() << "[Test_build] [DapVersionController] manager init";

    //fisrt init
    QtConcurrent::run([this]() {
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
                data.insert(LAST_VERSION,QJsonValue(s_numberVersion));
                data.insert(HAS_UPDATE,QJsonValue(s_hasUpdate));
                data.insert(MESSAGE,QJsonValue("Reply version"));
                data.insert(URL,QJsonValue(QString(s_urlPath + "../" + s_lastVersion.toString())));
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
            s_lastVersion = match.captured(0);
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

    s_numberVersion = s_lastVersion.toString().split("_").at(1).split("_").at(0);
    QStringList ver = s_numberVersion.split(".");
    s_numberVersion.replace(s_numberVersion.lastIndexOf('.'), 1, '-');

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

bool DapVersionController::installPack()
{
#ifdef Q_OS_LINUX
    createInstallScript();
    system("chmod 777 /opt/installScript.sh");
    system("/opt/installScript.sh &");
#elif defined Q_OS_WIN
    QString name = s_lastVersion.toString();
    QString path = Dap::UiSdkDefines::DEFAULT_DATA_PATH;
    path += name;
    s_downloadFilePath = path;

//    QNetworkRequest request;
//    request.setUrl(QUrl(s_urlPath + "../" + name));

//    s_downloadfile = new QFile(s_downloadFilePath);
//    if(s_downloadfile->exists())
//    {
//        s_downloadfile->remove();
//        s_downloadfile->deleteLater();
//        s_downloadfile = new QFile(s_downloadFilePath);
//    }
//    s_downloadfile->open(QIODevice::ReadWrite | QIODevice::Append);
//    QNetworkReply *reply = s_netManager->get(request);
//    connect(reply, &QNetworkReply::finished,this, &DapVersionController::downloadPack);

#endif

    return true;
}

#ifdef Q_OS_WIN
void DapVersionController::downloadPack()
{
    //    QNetworkReply *reply = qobject_cast<QNetworkReply *>(sender());
    //    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    //    QString path = Dap::UiSdkDefines::DEFAULT_DATA_PATH;
    //    QString pathPack = path + s_lastVersion.toString();

    //    if (reply->error() == QNetworkReply::NoError ||
    //        reply->error() == QNetworkReply::ContentNotFoundError)
    //    {
    //        s_downloadfile->write(reply->readAll());
    //        s_downloadfile->close();
    //    }
    //    else
    //        qWarning()<<"Download error";

    //    qInfo()<<"Reply finished. Status code: " << statusCode.toInt();

    //    reply->deleteLater();
    //    s_downloadfile->deleteLater();

    //    qInfo() << "Udpating wallet: "
    //            << QProcess::startDetached("schtasks.exe",
    //                                       QStringList({"/run", "/TN", pathPack}));
}
#endif

void DapVersionController::createInstallScript()
{
    QString path = Dap::UiSdkDefines::DEFAULT_DATA_PATH + "installScript.sh";
    QFile* installScript = new QFile(path);

    if(installScript->exists())
    {
        installScript->remove();
        installScript->deleteLater();
        installScript = new QFile(path);
    }
    if(installScript->open(QIODevice::ReadWrite | QIODevice::Append))
    {
        QTextStream out(installScript);
        // out <<" tty -s || exec x-terminal-emulator -e /opt/installScript.sh" << endl;
        // out <<"  I=$( wget -O cellframe-wallet.deb "+s_urlPath + "../" + s_lastVersion.toString()+ ")"<< endl;
        // out <<" P='cellframe-wallet.deb'" << endl;
        // out <<" sudo dpkg -i $P" << endl;
        // out <<"J=`dpkg -s cellframe-wallet | grep \"/Status\"/ `"<< endl;
        // out <<"if [ -n \"/$J\"/ ]"<< endl;
        // out <<"then" << endl;
        // out <<"    echo \"/==============================================================\"/"<< endl;
        // out <<"    echo                            $J                                  "<< endl;
        // out <<"    echo \"/==============================================================\"/"<< endl;
        // out <<"else"<< endl;
        // out <<"    echo \"/==============================================================\"/"<< endl;
        // out <<"    echo                            $J                                  "<< endl;
        // out <<"    echo \"/==============================================================\"/"<< endl;
        // out <<"fi"<< endl;
        // out <<"rm $P"<< endl;
        // out <<"cd /opt/cellframe-wallet/bin/"<<endl;
        // out <<"nohup  ./Cellframe-Wallet"<<endl;
        installScript->close();
    }
    delete installScript;
}

static DapWorkerAutoRegistrar<DapVersionController> reg("DapVersionController");
