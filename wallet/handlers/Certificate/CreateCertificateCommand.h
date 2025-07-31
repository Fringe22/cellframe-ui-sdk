#ifndef CREATECERTIFICATECOMMAND_H
#define CREATECERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to create a new certificate
 * 
 * This command handles certificate creation with optional metadata.
 * It corresponds to DapCertificateCommands::CreateCertificate.
 */
class CreateCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit CreateCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;

private:
    bool validateCreateParams(const QVariantMap &params, QString &errorMessage);
    QVariantMap prepareMetadata(const QVariantMap &params);
    bool addMetaDataToCert(const QString &certName, const QVariantMap &metaData);
};

#endif // CREATECERTIFICATECOMMAND_H 