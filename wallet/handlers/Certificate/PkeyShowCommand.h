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
public:
    explicit PkeyShowCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // PKEYSHOWCOMMAND_H
