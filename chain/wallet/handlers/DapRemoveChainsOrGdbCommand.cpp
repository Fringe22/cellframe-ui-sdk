#include "DapRemoveChainsOrGdbCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapRemoveChainsOrGdbCommand::DapRemoveChainsOrGdbCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapRemoveChainsOrGdbCommand::respondToClient(const QVariant &args)
{
    QString result = "";
    QVariant v_result = cmdList->removeChainsOrGdb(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return QString();
    QJsonObject objResult = jsonResult.object();

    if(objResult.contains("result")) {

        if(objResult["result"].isObject() || objResult["result"].isArray()) {
            // json
            qWarning() << "NEED JSON PARSING";
        } else {
            // string
            result = objResult["result"].toString();
        }

    } else {

        // get chains
        QString chains_str = "";
        if(objResult.contains("chains")) {
            QJsonObject chains = objResult["chains"].toObject();

            if(chains["result"].isObject() || chains["result"].isArray()) {
                // json
                qWarning() << "NEED JSON PARSING";
            } else {
                // string
                chains_str = chains["result"].toString();
            }
        }

        // get gdb
        QString gdb_str = "";
        if(objResult.contains("gdb")) {
            QJsonObject gdb = objResult["gdb"].toObject();

            if(gdb["result"].isObject() || gdb["result"].isArray()) {
                // json
                qWarning() << "NEED JSON PARSING";
            } else {
                // string
                gdb_str = gdb["result"].toString();
            }
        }

        // concatenate
        result = chains_str;
        if(result.length() > 0) result += "\n";
        result += gdb_str;
    }

    return result;
}
