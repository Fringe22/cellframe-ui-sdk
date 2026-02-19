#ifndef CREATECERTIFICATEDIRECTCOMMAND_H
#define CREATECERTIFICATEDIRECTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "../../../cpp-cellframe/SDKInterface/DapCertificateInterface.h"

extern "C" {
#include "dap_enc_key.h"
#include "dap_cert.h"
}

class CreateCertificateDirectCommand : public DapAbstractCertificateCommand
{
public:
    explicit CreateCertificateDirectCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    dap_cert_t* createCertificateDirect(const std::string& certName, dap_enc_key_type_t keyType);
    dap_cert_t* createCertificateDirectWithSeed(const std::string& certName, dap_enc_key_type_t keyType, const std::string& seed);

    bool addMetadataDirect(dap_cert_t* cert, const DapJsonObject& metadata);

    bool saveCertificateDirect(dap_cert_t* cert, const std::string& certName, const std::string& certDir);

    dap_enc_key_type_t signTypeToKeyType(const std::string& signType);

    DapCertificateInterface::MetadataMap jsonObjectToMetadataMap(const DapJsonObject& obj);
    DapCertificateInterface::MetadataValue jsonValueToMetadataValue(const DapJsonValue& val);
};

#endif // CREATECERTIFICATEDIRECTCOMMAND_H
