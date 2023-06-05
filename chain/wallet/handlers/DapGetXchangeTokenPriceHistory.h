#ifndef DAPGETXCHANGETOKENPRICEHISTORY_H
#define DAPGETXCHANGETOKENPRICEHISTORY_H

#include <QProcess>
#include <QRegExp>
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
    DapGetXchangeTokenPriceHistory(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPGETXCHANGETOKENPRICEHISTORY_H
