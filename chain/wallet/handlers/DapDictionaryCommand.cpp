#include "DapDictionaryCommand.h"
#include <QDataStream>
#include <QByteArray>

DapDictionaryCommand::DapDictionaryCommand(const QString &asServiceName, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand{asServiceName, parent, asCliPath}
    , m_dictionary(new HelpDictionaryServiceController(asCliPath))
{

}

DapDictionaryCommand::~DapDictionaryCommand()
{
    delete m_dictionary;
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapDictionaryCommand::respondToClient(const QVariant &args)
{
    if(!m_dictionary)
    {
        return {};
    }
    QJsonDocument result;
    QStringList params = args.toStringList();
    if(params[0] == "getNewDictionary")
    {
        result = m_dictionary->getNewJsonDictionary();
    }
    else if (params[0] == "getDictionary")
    {
        result = m_dictionary->getJsonDictionary();
    }
    QByteArray resByte;
    QDataStream streamer(&resByte, QIODevice::WriteOnly);
    streamer << result;

    return resByte.toHex();
}
