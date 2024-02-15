#include "DapCreatePassForWallet.h"

DapCreatePassForWallet::DapCreatePassForWallet(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapCreatePassForWallet::respondToClient(const QVariant &args)
{
    qDebug() << "[" << this->getName() << "] [respondToClient]";

    QStringList params = args.toStringList();

    if(params.first().isEmpty())
    {
        return QString("Error, password is not created");
    }

    QVariant v_res = cmdList->createPassForWallet(args);

    // if json :
    if(v_res.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return QString("Success");
    }

    // if string :
    QString result = v_res.toString();
    if(result.contains(SUCCESSFULL_MESSAGE))
    {
        return QString("Success");
    }
    return QString("Error, password is not created");
}
