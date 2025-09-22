#ifndef DELETECERTIFICATECOMMAND_H
#define DELETECERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to delete a certificate
 * 
 * This command removes a certificate from the system.
 * It corresponds to DapCertificateCommands::DeleteCertificate.
 */
class DeleteCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit DeleteCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DELETECERTIFICATECOMMAND_H 