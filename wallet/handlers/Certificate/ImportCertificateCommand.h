#ifndef IMPORTCERTIFICATECOMMAND_H
#define IMPORTCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to import a certificate (TODO - not yet implemented)
 * 
 * This command would import a certificate into the system.
 * It corresponds to DapCertificateCommands::ImportCertificate.
 * 
 * NOTE: This command is currently a placeholder and returns an error.
 */
class ImportCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit ImportCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;
};

#endif // IMPORTCERTIFICATECOMMAND_H 