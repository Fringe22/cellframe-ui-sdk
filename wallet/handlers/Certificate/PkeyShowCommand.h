#ifndef PKEYSHOWCOMMAND_H
#define PKEYSHOWCOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to show private key information
 * 
 * This command displays private key details for a certificate.
 * It corresponds to DapCertificateCommands::PkeyShow.
 */
class PkeyShowCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit PkeyShowCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;
};

#endif // PKEYSHOWCOMMAND_H 