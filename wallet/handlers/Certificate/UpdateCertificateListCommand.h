#ifndef UPDATECERTIFICATELISTCOMMAND_H
#define UPDATECERTIFICATELISTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "CertificateManager/DapCertificateType.h"

#include <QFileInfo>

/**
 * @brief Command to update the certificate list
 * 
 * This command refreshes the certificate list from the system.
 * It corresponds to DapCertificateCommands::UpdateCertificateList.
 */
class UpdateCertificateListCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit UpdateCertificateListCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    // Main command handler
    QVariant respondToClient(const QVariant &args) override;

private:
    // Helper methods for certificate processing
    QJsonObject getSimpleCertificateInfo(const QFileInfo &info, const DapCertificateType::DirType& dirType);
    DapCertificateType::AccessKeyType getAccessKeyType(const QString &certFilePath);
};

#endif // UPDATECERTIFICATELISTCOMMAND_H 