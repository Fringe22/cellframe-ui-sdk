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
    Q_OBJECT
    
public:
    explicit CreateCertificateDirectCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;

private:
    bool validateCreateParams(const QVariantMap &params, QString &errorMessage);
    
    dap_cert_t* createCertificateDirect(const QString &certName, dap_enc_key_type_t keyType);

    bool addMetadataDirect(dap_cert_t *cert, const QVariantMap &metadata);
    QVariantMap prepareMetadata(const QVariantMap &params);
    
    bool saveCertificateDirect(dap_cert_t *cert, const QString &certName, const QString &certDir);

    dap_enc_key_type_t signTypeToKeyType(const QString &signType);
    void cleanupCertificate(dap_cert_t *cert);
    
    DapCertificateInterface::MetadataMap qtMapToStdMap(const QVariantMap &qtMap);
    DapCertificateInterface::MetadataValue qtVariantToStdVariant(const QVariant &qtValue);
};

#endif // CREATECERTIFICATEDIRECTCOMMAND_H 
