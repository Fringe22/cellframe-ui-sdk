#ifndef EXPORTPUBLICCERTIFICATETOFILEDIRECTCOMMAND_H
#define EXPORTPUBLICCERTIFICATETOFILEDIRECTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "DapCertificateInterface.h"
#include "CertificateManager/DapCertificateType.h"
#include <string>

extern "C" {
#include "dap_cert.h"
}

class ExportPublicCertificateToFileDirectCommand : public DapAbstractCertificateCommand
{
public:
    explicit ExportPublicCertificateToFileDirectCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    DapCertificateType::AccessKeyType getAccessKeyType(const std::string& certFilePath);
    std::string exportPublicCertificateToFileDirect(const std::string& sourceCertPath, const std::string& newCertName, const std::string& targetDirectory);
};

#endif // EXPORTPUBLICCERTIFICATETOFILEDIRECTCOMMAND_H
