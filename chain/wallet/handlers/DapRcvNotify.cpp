#include "DapRcvNotify.h"

DapRcvNotify::DapRcvNotify(const QString &asServicename, QObject *parent, const QString &asCliPath)
: DapAbstractCommand(asServicename, parent, asCliPath)
{

}

void DapRcvNotify::notifedFromClient(const QVariant &args)
{
    emit clientResponded(args);
}
