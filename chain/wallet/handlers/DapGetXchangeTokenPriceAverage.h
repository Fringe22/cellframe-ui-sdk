#ifndef DAPGETXCHANGETOKENPRICEAVERAGE_H
#define DAPGETXCHANGETOKENPRICEAVERAGE_H

#include <QProcess>
#include <QRegExp>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

#include "DapAbstractCommand.h"

class DapGetXchangeTokenPriceAverage : public DapAbstractCommand
{
public:
    DapGetXchangeTokenPriceAverage(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    double currentTokenPrice {0.0};
    QString lastPrice {""};
};

#endif // DAPGETXCHANGETOKENPRICEAVERAGE_H
