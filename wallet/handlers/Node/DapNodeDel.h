#pragma once

#include <QObject>
#include <QString>


#include "DapAbstractCommand.h"

class DapNodeDel : public DapAbstractCommand
{
public:
    explicit DapNodeDel(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};
