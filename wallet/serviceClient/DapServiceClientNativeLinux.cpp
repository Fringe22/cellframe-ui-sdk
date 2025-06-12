#include "DapServiceClientNativeLinux.h"

#include <QtDebug>
//#include <QMessageBox>

DapServiceClientNativeLinux::DapServiceClientNativeLinux(const QString& asServiceName)
    : DapServiceClientNativeAbstract(asServiceName)
{
    QString dapServiceNameToLower = QString(m_sServiceName).toLower();
    QString cmd = QString("ps -C %1 > /dev/null").arg(m_sServiceName);
    m_checkIsServiceRunningCommand = strdup(cmd.toLatin1().data());

    m_cmdTemplate = QString("service " + dapServiceNameToLower) + " %1";

    qDebug() << "command for check is service running: " << m_checkIsServiceRunningCommand;
}

DapServiceClientNativeLinux::~DapServiceClientNativeLinux()
{
    delete m_checkIsServiceRunningCommand;
}

bool DapServiceClientNativeLinux::isServiceRunning()
{
    m_isServiceRunning =true;//  (::system(m_checkIsServiceRunningCommand) == 0);
    return m_isServiceRunning;
}

DapServiceError DapServiceClientNativeLinux::serviceRestart()
{
    qDebug() << "Restart service name" << m_cmdTemplate.arg("restart").toLatin1().data();

#ifndef Q_OS_IOS
    int retCode = ::system(m_cmdTemplate.arg("restart").toLatin1().data());
    qDebug() << "Restart result code:" << retCode;
    if(retCode != 0) {
        return DapServiceError::USER_COMMAND_ABORT;
    }

#endif

    return DapServiceError::NO_ERRORS;
}

/**
 * @brief SapNetworkClientNativeLinux::serviceStart
 */
DapServiceError DapServiceClientNativeLinux::serviceStart()
{
    #ifndef Q_OS_IOS
    // yes better use restart
    int ret = ::system(m_cmdTemplate.arg("restart").toLatin1().data());
    qDebug() << "serviceStart Result: " << ret;

    if(ret != 0) {
        return DapServiceError::USER_COMMAND_ABORT;
    }
#endif
    return DapServiceError::NO_ERRORS;
}

/**
 * @brief SapServiceClientNativeLinux::serviceStop
 */
DapServiceError DapServiceClientNativeLinux::serviceStop()
{
    #ifndef Q_OS_IOS
    int ret = ::system(m_cmdTemplate.arg("stop").toLatin1().data());
    qDebug() << "serviceStop result:" << ret;
    if(ret != 0) {
        return DapServiceError::USER_COMMAND_ABORT;
    }
#endif
    return DapServiceError::NO_ERRORS;
}
/**
 * @brief SapServiceClientNativeLinux::serviceInstallAndRun
 */
DapServiceError DapServiceClientNativeLinux::serviceInstallAndRun()
{
    return serviceStart();
}
