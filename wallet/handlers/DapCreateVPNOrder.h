#ifndef DAPCREATEVPNORDER_H
#define DAPCREATEVPNORDER_H

#include <QProcess>
#include <QString>

#include "DapAbstractCommand.h"

class DapCreateVPNOrder : public DapAbstractCommand
{
public:

    explicit DapCreateVPNOrder(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(Created order (.\S+))");

    const QString HASH = "hash";
signals:

};

#endif // DAPCREATEVPNORDER_H
