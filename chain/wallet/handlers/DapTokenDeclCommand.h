#ifndef DAPTOKENDECLCOMMAND_H
#define DAPTOKENDECLCOMMAND_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"

class DapTokenDeclCommand : public DapAbstractCommand
{
public:
    static const QString SUCCESS;
    static const QString MESSAGE;

    DapTokenDeclCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPTOKENDECLCOMMAND_H
