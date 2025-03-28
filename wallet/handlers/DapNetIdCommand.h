#ifndef DAPNETIDCOMMAND_H
#define DAPNETIDCOMMAND_H

#include <QObject>
#include <QString>

#include "DapAbstractCommand.h"

class DapNetIdCommand : public DapAbstractCommand
{
public:
    explicit DapNetIdCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPNETIDCOMMAND_H
