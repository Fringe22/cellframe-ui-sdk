#include "DapRequestBase.h"
#include "CellframeNode.h"
#include "CommandKeys.h"

DapRequestBase::DapRequestBase(QObject *parent)
    : QObject(parent)
{
}

DapRequestBase::DapRequestBase(const OperationContext& context, QObject *parent)
    : QObject(parent)
    , m_context(context)
{
}

QString DapRequestBase::getNodeUrl(const QVariantMap& params) const
{
    // Context nodeUrl takes priority, fallback to params for backward compatibility
    if (!m_context.nodeUrl.isEmpty()) {
        return m_context.nodeUrl;
    }
    return params.value(Dap::KeysParam::NODE_URL).toString();
}

QVariant DapRequestBase::requestToNodeJSON(QString cmd, const QString& nodeUrl)
{
    QJsonParseError jsonError;
    QByteArray byteArray = cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(cmd.toStdString(), true).c_str();
    QString jsonString = QString::fromUtf8(byteArray);

    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonString.toUtf8(), &jsonError);
    return QVariant(jsonDoc);
}

QVariant DapRequestBase::requestToNodeCLI(QString cmd, const QString& nodeUrl)
{
    return QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand(cmd.toStdString(), false));
}

QVariant DapRequestBase::getError(const QString &message)
{
    QJsonObject error;
    qDebug() << "[" << this->metaObject()->className() << "] " << message;
    error.insert(Dap::JsonKeys::ERRORS_AS_NODE_KEY, message);
    return QJsonDocument(error);
}

Dap::JsonCommandsRespond DapRequestBase::getJsonResult(const QVariant& resultVar, const QString& command)
{
    const QString RESULT_TEXT_JSON = "result";
    const QString ERROR_TEXT_JSON = "errors";

    Dap::JsonCommandsRespond respond;
    QJsonDocument resultDocument = resultVar.toJsonDocument();
    if(resultDocument.isNull())
    {
        qWarning() << "Couldn't get JsonDocument (" << command << ")";
        return {};
    }
    QJsonObject resultObject = resultDocument.object();
    QString error{""};
    if(resultObject.contains(Dap::JsonKeys::ERRORS_AS_NODE_KEY) && resultObject[Dap::JsonKeys::ERRORS_AS_NODE_KEY].isString())
    {
        error = resultObject[Dap::JsonKeys::ERRORS_AS_NODE_KEY].toString();

    }
    else if(resultObject[RESULT_TEXT_JSON].toArray().first().toObject().contains(ERROR_TEXT_JSON))
    {
        auto errorObjectArray = resultObject[RESULT_TEXT_JSON].toArray().first().toObject()[ERROR_TEXT_JSON].toArray().first().toObject();
        if(!errorObjectArray.isEmpty())
        {
            QString errorCode{""};
            QString errorMessage{""};

            QString resultError{""};

            if(errorObjectArray.contains("code"))
            {
                errorCode = errorObjectArray["code"].toString();
                resultError = resultError + " Code: " + errorCode;
            }
            else
            {
                qWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --"
                           << command << "-- The -code- element was not found";
            }

            if(errorObjectArray.contains("message"))
            {
                errorMessage = QString::number(errorObjectArray["message"].toInt());
                resultError = resultError + " Message: " + errorMessage;
            }
            else
            {
                qWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --"
                           << command << "-- The -message- element was not found";
            }

            if(resultError.isEmpty())
            {
                error = "There have been changes in the responses from the node.";
                qWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --"
                           << command << "-- The null element does not contain the error element.";
            }
            else
            {
                error = resultError;
            }
        }
        else
        {
            error = "There have been changes in the responses from the node.";
            qWarning() << "[DapRequestBase] [getJsonResult] Changed the error output for command --"
                       << command << "-- The array is empty.";
        }
    }
    respond.result = resultObject[RESULT_TEXT_JSON];
    respond.error = error;
    return respond;
}

QString DapRequestBase::getError(const QJsonValue &json)
{
    if(json.isArray() && json.toArray().first().isObject())
    {
        auto errObj = json.toArray()[0].toObject();
        if(!errObj.contains("error")) return QString();
        auto errMsg = errObj["error"].toObject();
        if(!errMsg.contains("message")) return QString();
        return errMsg["message"].toString();
    }
    return QString();
}

bool DapRequestBase::testJsonBlock(bool expression, const QString& message, const QString& commentForLog)
{
    if(expression)
    {
        qWarning() << QString("[%1] The output of the node has changed or some kind of error has occurred.(%2)").arg(commentForLog).arg(message);
        return false;
    }
    return true;
}
