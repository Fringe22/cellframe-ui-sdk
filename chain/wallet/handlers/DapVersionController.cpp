#include "DapVersionController.h"

const QString DapVersionController::LAST_VERSION = "lastVersion";
const QString DapVersionController::HAS_UPDATE = "hasUpdate";
const QString DapVersionController::MESSAGE = "message";
const QString DapVersionController::URL = "url";

DapVersionController::DapVersionController(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
    QString os_name;
#ifdef Q_OS_WIN
#define DOWNLOAD_PATH QString("C:/Users/Public/Documents/Cellframe-Dashboard/data/")
#define SCRIPT_PATH QString("C:/Users/Public/Documents/Cellframe-Dashboard/data/")
    os_name = "windows";
    s_suffix =  QString(".exe");

#elif defined Q_OS_LINUX
#define DOWNLOAD_PATH QString("/opt/")
#define SCRIPT_PATH QString("/opt/")
    os_name = "linux";
    s_suffix =  QString(".deb");

#elif defined Q_OS_MAC
#define DOWNLOAD_PATH QString("/Users/%1/Applications/").arg(getenv("USER"))
#define SCRIPT_PATH QString("/Users/%1/Applications/").arg(getenv("USER"))
    os_name = "macos";
    s_suffix =  QString(".pkg");

#elif defined Q_OS_ANDROID
    os_name = "android";
    s_suffix =  QString(".apk");
#endif
    if(DAP_BRAND_LO == "cellframe-wallet")
        s_urlPath = QString("https://pub.cellframe.net/%1/%2/main/latest/").arg(os_name).arg(DAP_BRAND_LO);
    else
        s_urlPath = QString("https://pub.cellframe.net/%1/%2/master/latest/").arg(os_name).arg(DAP_BRAND_LO);

//    s_urlPath = QString("https://pub.cellframe.net/%1/cellframe-dashboard/master/latest/").arg(os_name);

//    QString ver1 = "Cellframe-Dashboard 2.10-14 installer";
//    QString ver2 = "cellframe-dashboard-2.10-14-amd64";
//    QString ver3 = "Cellframe-Dashboard-2.10-14";

//    QString str1 = ver1.split("Cellframe-Dashboard ").at(1).split(s_suffix).at(0).split("installer").at(0);
//    QString str2 = ver2.split("cellframe-dashboard-").at(1).split(s_suffix).at(0).split("-amd64").at(0);
//    QString str3 = ver3.split("Cellframe-Dashboard-").at(1).split(s_suffix).at(0);

//    s_urlPath = QString("https://pub.cellframe.net/%1/cellframe-dashboard/master/latest/").arg(os_name);

    if(DAP_BRAND_LO == "cellframe-wallet")
        s_urlPath = QString("https://pub.cellframe.net/%1/%2/main/latest/").arg(os_name).arg(DAP_BRAND_LO);
    else
        s_urlPath = QString("https://pub.cellframe.net/%1/%2/master/latest/").arg(os_name).arg(DAP_BRAND_LO);

//    QString ver1 = "Cellframe-Dashboard 2.10-14 installer";
//    QString ver2 = "cellframe-dashboard-2.10-14-amd64";
//    QString ver3 = "Cellframe-Dashboard-2.10-14";

//    QString str1 = ver1.split("Cellframe-Dashboard ").at(1).split(s_suffix).at(0).split("installer").at(0);
//    QString str2 = ver2.split("cellframe-dashboard-").at(1).split(s_suffix).at(0).split("-amd64").at(0);
//    QString str3 = ver3.split("Cellframe-Dashboard-").at(1).split(s_suffix).at(0);

    s_netManager = new QNetworkAccessManager(this);
    checkUpdate();
}


/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapVersionController::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapVersionController::respondToClient";

    QJsonObject resultObj;

    if(params[0] == "version")
    {
        checkUpdate();
        quint64 savedTime = QDateTime::currentSecsSinceEpoch();

        while(!s_flagWait){

            if(QDateTime::currentSecsSinceEpoch() - savedTime >= 10)
            {
                qWarning()<<"Excessive waiting time for a response from the site";
                s_error = "Excessive waiting time for a response from the site";
                s_flagWait = true;
            }

            QCoreApplication::processEvents(QEventLoop::AllEvents);
        }
        if(s_error == ""){
            resultObj.insert(LAST_VERSION,QJsonValue(s_numberVersion));
            resultObj.insert(HAS_UPDATE,QJsonValue(s_hasUpdate));
            resultObj.insert(MESSAGE,QJsonValue("Reply version"));
            resultObj.insert(URL,QJsonValue(QString(s_urlPath + "../" + s_lastVersion.toString())));
        }else{
            resultObj.insert(MESSAGE,QJsonValue("Error. " + s_error));
        }
    }
    else if(params[0] == "update")
    {
        //TODO
//        resultObj.insert(MESSAGE,QJsonValue("The update process has started."));
//        return installPack() ? resultObj:resultObj;
    }
    else if(params[0] == "version node")
    {
        QProcess process;
        QString command = QString("%1 version").arg(CLI_PATH);
        QString result = requestToNode(command);

        if(result.contains("cellframe-node version"))
        {
            result = result.split("version")[1];
            result = result.split('\n', QString::SkipEmptyParts).first().trimmed();
            resultObj.insert(LAST_VERSION,QJsonValue(result));
            resultObj.insert(MESSAGE,QJsonValue("Reply node version"));
        }
        else
            resultObj.insert(MESSAGE,QJsonValue("Error. " + result));
    }

    return resultObj;
}

void DapVersionController::checkUpdate()
{
    s_flagWait = false;
    QNetworkRequest request;
    request.setUrl(QUrl(s_urlPath));

    QNetworkReply *reply = s_netManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &DapVersionController::rcvVersion);
}

void DapVersionController::rcvVersion()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply *>(sender());
    s_error = "";

    if (reply->error() == QNetworkReply::NoError){
        QByteArray content= reply->readAll();
        QTextCodec *codec = QTextCodec::codecForName("utf8");
        QString str = codec->toUnicode(content.data());
        QRegExp rw("[\\w+\\s+-\\.]+" + s_suffix);
        QString fileName;
        rw.indexIn(str);
        fileName = rw.cap(0);

        if(fileName != ""){
            s_lastVersion = fileName;
            s_hasUpdate = compareVersion();
//            installPack(); FOR DEBUG WIN
        }
    }else{
        qWarning()<<reply->errorString();
        s_error = reply->errorString();
    }

    reply->deleteLater();
    if(!s_flagWait)
        s_flagWait = true;
}

bool DapVersionController::compareVersion()
{
    QString currVersion = DAP_VERSION;

    s_numberVersion = s_lastVersion.toString().split("_").at(1).split("_").at(0);
    QStringList ver = s_numberVersion.split(".");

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
    QString path = DOWNLOAD_PATH;
    path += name;
    s_downloadFilePath = path;

    QNetworkRequest request;
    request.setUrl(QUrl(s_urlPath + "../" + name));

    s_downloadfile = new QFile(s_downloadFilePath);
    if(s_downloadfile->exists())
    {
        s_downloadfile->remove();
        s_downloadfile->deleteLater();
        s_downloadfile = new QFile(s_downloadFilePath);
    }
    s_downloadfile->open(QIODevice::ReadWrite | QIODevice::Append);
    QNetworkReply *reply = s_netManager->get(request);
    connect(reply, &QNetworkReply::finished,this, &DapVersionController::downloadPack);

#endif

    return true;
}


void DapVersionController::downloadPack()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply *>(sender());
    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    QString path = DOWNLOAD_PATH;
    QString pathPack = path + s_lastVersion.toString();

    if (reply->error() == QNetworkReply::NoError)
    {
        s_downloadfile->write(reply->readAll());
        s_downloadfile->close();
    }
    else
        qWarning()<<"Download error";

    qInfo()<<"Reply finished. Status code: " << statusCode.toInt();

    reply->deleteLater();
    s_downloadfile->deleteLater();

    qInfo() << "Udpating dashboard: "
            << QProcess::startDetached("schtasks.exe",
               QStringList({"/run", "/TN", pathPack}));
}

void DapVersionController::createInstallScript()
{
    QString path = SCRIPT_PATH + "installScript.sh";
    s_installScript = new QFile(path);

    if(s_installScript->exists())
    {
        s_installScript->remove();
        s_installScript->deleteLater();
        s_installScript = new QFile(path);
    }
    if(s_installScript->open(QIODevice::ReadWrite | QIODevice::Append))
    {
        QTextStream out(s_installScript);
        out <<" tty -s || exec x-terminal-emulator -e /opt/installScript.sh" << endl;
        out <<"  I=$( wget -O cellframe-dashboard.deb "+s_urlPath + "../" + s_lastVersion.toString()+ ")"<< endl;
        out <<" P='cellframe-dashboard.deb'" << endl;
        out <<" sudo dpkg -i $P" << endl;
        out <<"J=`dpkg -s cellframe-dashboard | grep \"/Status\"/ `"<< endl;
        out <<"if [ -n \"/$J\"/ ]"<< endl;
        out <<"then" << endl;
        out <<"    echo \"/==============================================================\"/"<< endl;
        out <<"    echo                            $J                                  "<< endl;
        out <<"    echo \"/==============================================================\"/"<< endl;
        out <<"else"<< endl;
        out <<"    echo \"/==============================================================\"/"<< endl;
        out <<"    echo                            $J                                  "<< endl;
        out <<"    echo \"/==============================================================\"/"<< endl;
        out <<"fi"<< endl;
        out <<"rm $P"<< endl;
        out <<"cd /opt/cellframe-dashboard/bin/"<<endl;
        out <<"nohup  ./Cellframe-Dashboard"<<endl;
        s_installScript->close();
    }
}
