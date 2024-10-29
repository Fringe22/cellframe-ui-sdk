#ifndef DAPSRVSTAKEDELEGATECOMMAND_H
#define DAPSRVSTAKEDELEGATECOMMAND_H

#include "DapAbstractCommand.h"
#include <QRegularExpression>
#include <QString>

class DapSrvStakeDelegateCommand : public DapAbstractCommand
{
public:
    explicit DapSrvStakeDelegateCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QString OK_RESULT_TEXT = "SAVE TO TAKE";
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(Stake transaction (.\S+) has done)");
};

#endif // DAPSRVSTAKEDELEGATECOMMAND_H
