#pragma once

#include "DapAbstractCommand.h"
#include <QVariant>

class DapQueueWalletInfoCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    /// @param asCliPath The path to cli nodes.
    DapQueueWalletInfoCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

    QByteArray buffer;
signals:
    void queuedUpdated(const QVariant& doc);
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
    void notifyToClient(const QVariant &args = QVariant()) override;
    void notifedFromService(const QVariant &args = QVariant()) override;
    void queueDataUpdate(const QVariant& data);
private:
    QVariant m_queueData;
};
