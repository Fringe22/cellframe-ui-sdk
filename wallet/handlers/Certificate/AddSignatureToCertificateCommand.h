#ifndef ADDSIGNATURETOCERTIFICATECOMMAND_H
#define ADDSIGNATURETOCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to add signature to certificate
 *
 * This command adds a signature to an existing certificate.
 * It corresponds to DapCertificateCommands::AddSignatureToCertificate.
 */
class AddSignatureToCertificateCommand : public DapAbstractCertificateCommand
{
public:
    explicit AddSignatureToCertificateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // ADDSIGNATURETOCERTIFICATECOMMAND_H
