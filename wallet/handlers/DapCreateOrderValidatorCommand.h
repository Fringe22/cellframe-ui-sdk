#pragma once

#include "DapAbstractCommand.h"
#include <QRegularExpression>

class DapCreateOrderValidatorCommand : public DapAbstractCommand
{
public:
    explicit DapCreateOrderValidatorCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};
