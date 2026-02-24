#ifndef CREATECERTIFICATECOMMAND_H
#define CREATECERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

class CreateCertificateCommand : public DapAbstractCertificateCommand
{
public:
    explicit CreateCertificateCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    bool addMetaDataToCert(const std::string& certName, const DapJsonObject& metaData);
};

#endif // CREATECERTIFICATECOMMAND_H
