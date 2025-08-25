#ifndef GETCERTIFICATELISTCOMMAND_H
#define GETCERTIFICATELISTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "CertificateManager/DapCertificateType.h"
#include "DapCertificateInterface.h"

#include <QFileInfo>

/**
 * @brief Command to get the list of available certificates
 * 
 * This command retrieves all certificates from the system.
 * It corresponds to DapCertificateCommands::GetCertificateList.
 * Supports custom paths parameter for additional certificate directories.
 */
class GetCertificateListCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit GetCertificateListCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    // Main command handler
    QVariant respondToClient(const QVariant &args) override;

private:
    // Helper methods for certificate processing
    QJsonObject getSimpleCertificateInfo(const QFileInfo &info);
    DapCertificateType::AccessKeyType getAccessKeyType(const QString &certFilePath);
    DapCertificateType::AccessKeyType convertAccessKeyType(DapCertificateInterface::AccessKeyType sdkType);
};

#endif // GETCERTIFICATELISTCOMMAND_H 