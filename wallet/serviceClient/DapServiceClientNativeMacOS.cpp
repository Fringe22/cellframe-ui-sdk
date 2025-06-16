#include "DapServiceClientNativeMacOS.h"

#include <QtDebug>
//#include <QMessageBox>

DapServiceClientNativeMacOS::DapServiceClientNativeMacOS(const QString &asServiceName)
    : DapServiceClientNativeAbstract(asServiceName)
{
    QString dapServiceNameToLower = QString(m_sServiceName).toLower();
    QString cmd = QString("ps -C %1 > /dev/null").arg(m_sServiceName);
    m_checkIsServiceRunningCommand = strdup(cmd.toLatin1().data());

    m_cmdTemplate = QString("service " + dapServiceNameToLower) + " %1";

    qDebug() << "command for check is service running: " << m_checkIsServiceRunningCommand;
}

DapServiceClientNativeMacOS::~DapServiceClientNativeMacOS()
{
    delete m_checkIsServiceRunningCommand;
}

bool DapServiceClientNativeMacOS::isServiceRunning()
{
    m_isServiceRunning =true;//  (::system(m_checkIsServiceRunningCommand) == 0);
    return m_isServiceRunning;
}

DapServiceError DapServiceClientNativeMacOS::serviceRestart()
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
 * @brief SapNetworkClientNativeMacOS::serviceStart
 */
DapServiceError DapServiceClientNativeMacOS::serviceStart()
{
    // yes better use restart
#ifndef Q_OS_IOS
    int ret = ::system(m_cmdTemplate.arg("restart").toLatin1().data());
    qDebug() << "serviceStart Result: " << ret;

    if(ret != 0) {
        return DapServiceError::USER_COMMAND_ABORT;
    }
#endif
    return DapServiceError::NO_ERRORS;
}

/**
 * @brief SapServiceClientNativeMacOS::serviceStop
 */
DapServiceError DapServiceClientNativeMacOS::serviceStop()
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
 * @brief SapServiceClientNativeMacOS::serviceInstallAndRun
 */
DapServiceError DapServiceClientNativeMacOS::serviceInstallAndRun()
{
    return serviceStart();
}
