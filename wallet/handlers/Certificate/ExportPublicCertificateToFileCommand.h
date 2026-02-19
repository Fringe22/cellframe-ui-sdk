#ifndef EXPORTPUBLICCERTIFICATETOFILECOMMAND_H
#define EXPORTPUBLICCERTIFICATETOFILECOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "CertificateManager/DapCertificateType.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <string>

/**
 * @brief Command to export public certificate to file
 *
 * This command exports a public certificate to a specified file.
 * It corresponds to DapCertificateCommands::ExportPublicCertificateToFile.
 */
class ExportPublicCertificateToFileCommand : public DapAbstractCertificateCommand
{
public:
    explicit ExportPublicCertificateToFileCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    DapJsonObject getSimpleCertificateInfo(const std::string& filePath, DapCertificateType::DirType dirType);
    DapCertificateType::AccessKeyType getAccessKeyType(const std::string& certFilePath);
};

#endif // EXPORTPUBLICCERTIFICATETOFILECOMMAND_H
