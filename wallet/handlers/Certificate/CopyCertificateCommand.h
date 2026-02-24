#ifndef COPYCERTIFICATECOMMAND_H
#define COPYCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to copy a certificate
 *
 * This command copies a certificate file to a destination directory.
 * It corresponds to DapCertificateCommands::MoveCertificate (copy operation).
 */
class CopyCertificateCommand : public DapAbstractCertificateCommand
{
public:
    explicit CopyCertificateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    bool validateCopyParams(const DapJsonObject& params, std::string& errorMessage);
};

#endif // COPYCERTIFICATECOMMAND_H
