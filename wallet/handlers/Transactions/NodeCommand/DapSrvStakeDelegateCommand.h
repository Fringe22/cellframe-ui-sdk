#ifndef DAPSRVSTAKEDELEGATECOMMAND_H
#define DAPSRVSTAKEDELEGATECOMMAND_H

#include "handlers/DapAbstractCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSrvStakeDelegateCommand : public DapAbstractCommand
{
public:
    explicit DapSrvStakeDelegateCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPSRVSTAKEDELEGATECOMMAND_H
