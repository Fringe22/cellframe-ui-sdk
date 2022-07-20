#include "DapGetXchangeTokenPair.h"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTokenPair::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{

    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapGetXchangeTokenPair::respondToClient";

    QString net = arg1.toString();

    QString command = QString("%1 srv_xchange token_pair -net %2 list all")
            .arg(m_sCliPath).arg(net);

    QProcess process;

    qDebug() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());

    qDebug() << "result:" << result;

    int index = result.indexOf("\n");

    QStringList pairs = result.mid(index+1).split(' ', QString::SkipEmptyParts);

    qDebug() << "pairs:";

    QJsonArray arrPairs;

    for(auto p : pairs)
    {
        if (p.contains(":"))
        {
            QStringList pair = p.split(":");
            qDebug() << pair;

            QJsonObject orderObj;
            orderObj.insert("token1", pair.first());
            orderObj.insert("token2", pair.last());
            arrPairs.append(orderObj);
        }
    }

    QJsonDocument docResult;
    docResult.setArray(arrPairs);

    return docResult.toJson();
}
