/****************************************************************************
**
** This file is part of the libdap-qt-ui-chain-wallet library.
**
** The class implements the command interface.
**
****************************************************************************/

#ifndef DAPABSTRACTCOMMAND_H
#define DAPABSTRACTCOMMAND_H

#include <QObject>
#include <QVariant>
#include <QRegularExpression>

#include "DapCommandList.h"

#include "CommandKeys.h"

class DapAbstractCommand : public QObject
{
    Q_OBJECT
public:
    const QString& getName() const {return m_sName;}
signals:
    /// This signal is for the case if we are working without a service
    /// and just need to get a response from the node
    void toDataSignal(const QVariant &args);
    /// A signal sending a response from the node and converted in the right way
    void dataGetedSignal(const QVariant& reply);

public slots:
    /// The slot is needed for multithreading so that all 
    /// processing takes place in the service stream. 
    void replyToClient(const QVariant &args);

    virtual QVariant respondToClient(const QVariant &args = QVariant());

    QString requestToNode(QString cmd);
protected:
    explicit DapAbstractCommand(const QString &asServiceName, QObject *parent = nullptr, const QString &asCliPath = QString(), const QString &asToolPath = QString());

    void addWeb3Result(QJsonObject& result, const QVariant& args);

    virtual void initRegularRequestController() {}
    QString getParamsByKey(const QString& key, const  QStringList& params);
    QString checkFeeInfo(QVariantMap& data);
protected:
    /// Parent.
    QObject * m_parent {nullptr};

    /// Common result key for json-rpc
    const QString RESULT_KEY = "result";

    const QString WEB3_KEY = "web3";

    const QString ERROR_KEY = "error";
    const QString WALLET_NON_ACTIVE_KEY = "non-Active";

    /// Ptr to commandList class
    DapCommandList* cmdList;

    QString m_sName;
};

#endif // DAPABSTRACTCOMMAND_H

