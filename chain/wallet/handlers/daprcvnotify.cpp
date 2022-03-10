#include "daprcvnotify.h"

DapRcvNotify::DapRcvNotify(const QString &asServicename, QObject *parent, const QString &asCliPath)
: DapAbstractCommand(asServicename, parent, asCliPath)
{

}

void DapRcvNotify::notifedFromService(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3, const QVariant &arg4, const QVariant &arg5, const QVariant &arg6, const QVariant &arg7, const QVariant &arg8, const QVariant &arg9, const QVariant &arg10)
{
    qDebug() << "notifedFromService" << arg1;
    emit clientNotifed(arg1);
}


