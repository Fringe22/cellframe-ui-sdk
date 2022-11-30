#ifndef DAPWALLETACTIVATEORDEACTIVATECOMMAND_H
#define DAPWALLETACTIVATEORDEACTIVATECOMMAND_H

#include <QProcess>

#include "DapAbstractCommand.h"

class DapWalletActivateOrDeactivateCommand : public DapAbstractCommand
{
public:
    explicit DapWalletActivateOrDeactivateCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &arg1 = QVariant(), const QVariant &arg2 = QVariant(),    //original
                             const QVariant &arg3 = QVariant(), const QVariant &arg4 = QVariant(),
                             const QVariant &arg5 = QVariant(), const QVariant &arg6 = QVariant(),
                             const QVariant &arg7 = QVariant(), const QVariant &arg8 = QVariant(),
                             const QVariant &arg9 = QVariant(), const QVariant &arg10 = QVariant()) override;




};


#endif // DAPWALLETACTIVATEORDEACTIVATECOMMAND_H
