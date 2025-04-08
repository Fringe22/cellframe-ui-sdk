#ifndef DAPXCHANGEORDERREMOVE_H
#define DAPXCHANGEORDERREMOVE_H

#include <QProcess>
#include <QString>

#include "handlers/DapAbstractCommand.h"

class DapXchangeOrderRemove : public DapAbstractCommand
{
public:

    static const QString SUCCESS;
    static const QString MESSAGE;

    DapXchangeOrderRemove(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(hash (.\S+))");

    const QString HASH = "tx_hash";
};

#endif // DAPXCHANGEORDERREMOVE_H
