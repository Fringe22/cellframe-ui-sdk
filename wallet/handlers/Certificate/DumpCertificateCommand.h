#ifndef DUMPCERTIFICATECOMMAND_H
#define DUMPCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <string>

/**
 * @brief Command to dump (display) certificate information
 *
 * This command retrieves and displays certificate details from various locations.
 * It corresponds to DapCertificateCommands::DumpCertificate.
 */
class DumpCertificateCommand : public DapAbstractCertificateCommand
{
public:
    explicit DumpCertificateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    DapJsonObject parseCertificateInfo(const std::string& certFilePath);
    std::string resolveCertificatePath(const std::string& certName, const std::string& certPath, const std::string& categoryCert);
};

#endif // DUMPCERTIFICATECOMMAND_H
