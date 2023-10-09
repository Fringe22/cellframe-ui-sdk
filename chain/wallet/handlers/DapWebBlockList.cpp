#include "DapWebBlockList.h"

DapWebBlockList::DapWebBlockList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

void DapWebBlockList::notifedFromClient(const QVariant &args)
{
    emit clientResponded(args);
}
