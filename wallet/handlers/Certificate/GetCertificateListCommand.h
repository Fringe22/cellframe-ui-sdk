#ifndef GETCERTIFICATELISTCOMMAND_H
#define GETCERTIFICATELISTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "CertificateManager/DapCertificateType.h"
#include "DapCertificateInterface.h"

class GetCertificateListCommand : public DapAbstractCertificateCommand
{
public:
    explicit GetCertificateListCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    DapJsonObject getSimpleCertificateInfo(const std::string& filePath, const std::string& fileName, const std::string& directory);
    DapCertificateType::AccessKeyType getAccessKeyType(const std::string& certFilePath);
    DapCertificateType::AccessKeyType convertAccessKeyType(DapCertificateInterface::AccessKeyType sdkType);
};

#endif // GETCERTIFICATELISTCOMMAND_H
