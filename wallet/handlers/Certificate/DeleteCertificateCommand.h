#ifndef DELETECERTIFICATECOMMAND_H
#define DELETECERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to delete a certificate
 *
 * This command deletes a certificate file from the system.
 * It corresponds to DapCertificateCommands::DeleteCertificate.
 */
class DeleteCertificateCommand : public DapAbstractCertificateCommand
{
public:
    explicit DeleteCertificateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // DELETECERTIFICATECOMMAND_H
