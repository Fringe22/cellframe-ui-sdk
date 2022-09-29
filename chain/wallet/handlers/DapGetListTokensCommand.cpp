#include "DapGetListTokensCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetListTokensCommand::DapGetListTokensCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetListTokensCommand::respondToClient(const QVariant &arg1, const QVariant &arg2, const QVariant &arg3,
                                              const QVariant &arg4, const QVariant &arg5, const QVariant &arg6,
                                              const QVariant &arg7, const QVariant &arg8, const QVariant &arg9,
                                              const QVariant &arg10)
{
    Q_UNUSED(arg1)
    Q_UNUSED(arg2)
    Q_UNUSED(arg3)
    Q_UNUSED(arg4)
    Q_UNUSED(arg5)
    Q_UNUSED(arg6)
    Q_UNUSED(arg7)
    Q_UNUSED(arg8)
    Q_UNUSED(arg9)
    Q_UNUSED(arg10)

    qDebug() << "DapGetListTokensCommand::respondToClient";

    QJsonArray array;

    QStringList netlist;
    QProcess process;
    QString command = QString("%1 net list").arg(m_sCliPath);

    qDebug() << "command:" << command;
    process.start(command);
    process.waitForFinished(-1);
    QString result = QString::fromLatin1(process.readAll());
//    qDebug() << "result:" << result;

    result.remove(' ');
    result.remove('\r');
    result.remove('\t');
    result.remove("Networks:");

    if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
        netlist = result.split('\n', QString::SkipEmptyParts);

    QString tempResult;

    bool update = arg1.toString() == "update";

    for (QString net : netlist)
    {
        QJsonObject obj;
        obj.insert("network", net);
        qDebug()<<net;
        QJsonArray arrTokens;

        command = QString("%1 ledger list coins -net %2").arg(m_sCliPath).arg(net);

        QProcess process;
        qDebug() << "command:" << command;
        process.start(command);
        process.waitForFinished(-1);
        result = QString::fromLatin1(process.readAll());

        tempResult.append(result);
//        qDebug() << "result:" << result;

//        (')([^']+)
        QRegularExpression rx(R"(^-->Token name \'(.+)\'\, type (.+)\, flags: (.+)\n\tSupply \(current\/total\) (.+)\n\tDecimals: (.+)\n\tAuth signs \(valid\/total\) (.+)\n\tTotal emissions (.+))", QRegularExpression::MultilineOption);
        QRegularExpressionMatchIterator itr = rx.globalMatch(result);

        while (itr.hasNext())
        {
            QRegularExpressionMatch match = itr.next();

            /*
             * 1 - token name
             * 2 - type
             * 3 - flags
             * 4 - supply
             * 5 - decimals
             * 6 - auth signs
             * 7 - total emissions
             */

            QJsonObject tokenObject;

            tokenObject.insert("name", match.captured(1));
            tokenObject.insert("type", match.captured(2));
            tokenObject.insert("flags", match.captured(3));

            QStringList supply = match.captured(4).split("/");
            tokenObject.insert("current_supply", supply[0]);

#ifdef Q_OS_WINDOWS
                supply[1] = supply[1].remove("\r");
#endif
            tokenObject.insert("total_supply", supply[1]);
            tokenObject.insert("decimals", match.captured(5));
            tokenObject.insert("auth_signs", match.captured(6));
            tokenObject.insert("total_emissions", match.captured(7));

            arrTokens.append(tokenObject);
        }
        obj.insert("tokens", arrTokens);
        array.append(obj);
    }


    if (tempResult != lastResult || !update)
    {
        lastResult = tempResult;

        qDebug() << "lastResult" << lastResult;

        QJsonDocument docResult;
        docResult.setArray(array);

        return docResult.toJson();
    }
    else
    {
        qDebug() << "isEqual";

        return QVariant(QString("isEqual"));
    }
//    QJsonDocument docResult;
//    docResult.setArray(array);

//    return docResult.toJson();
}

QString DapGetListTokensCommand::deleteZeros(QString balance)
{
    if(balance == "0") return balance;
    if(balance.length() > 19)
        balance.insert(balance.length()-18,'.');
    else{
        int size = balance.length();
        for(int i = 0; i < 18-size; i++)
            balance.insert(0,'0');
        balance.insert(0,'.');
    }

    while (balance.back() == '0')
        balance.remove(balance.length()-1, 1);
    if (balance.back() == '.')
        balance.remove(balance.length()-1, 1);

    balance.remove( QRegExp("^[0]*") );
    if(balance.at(0) == '.')
        balance.insert(0,'0');

    return balance;
}
