#ifndef DAPTOKENEMISSIONCOMMAND_H
#define DAPTOKENEMISSIONCOMMAND_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"

class DapTokenEmissionCommand : public DapAbstractCommand
{
public:

    static const QString SUCCESS;
    static const QString MESSAGE;

    DapTokenEmissionCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPTOKENEMISSIONCOMMAND_H
