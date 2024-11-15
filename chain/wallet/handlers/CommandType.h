#pragma once
#include <QObject>
#include <QString>

namespace Command
{
    struct QueueInfoConteiner
    {
        QString walletName = QString();
        QString networkName = QString();
        QString ticker = QString();
        QString value = QString();
        QString fee = QString();
    };

}
    Q_DECLARE_METATYPE(Command::QueueInfoConteiner)
