#ifndef DAPGETXCHANGETOKENPRICEHISTORY_H
#define DAPGETXCHANGETOKENPRICEHISTORY_H

#include <QProcess>
#include <QRegularExpression>
#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDateTime>
#include <QLocale>

#include "DapAbstractCommand.h"

class DapGetXchangeTokenPriceHistory : public DapAbstractCommand
{

public:
    DapGetXchangeTokenPriceHistory(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPGETXCHANGETOKENPRICEHISTORY_H
