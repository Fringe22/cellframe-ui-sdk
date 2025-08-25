#ifndef EXPORTPUBLICCERTIFICATETOFILECOMMAND_H
#define EXPORTPUBLICCERTIFICATETOFILECOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "CertificateManager/DapCertificateType.h"

#include <QFileInfo>

/**
 * @brief Command to export public certificate to file
 * 
 * This command exports a public certificate to a specified file.
 * It corresponds to DapCertificateCommands::ExportPublicCertificateToFile.
 */
class ExportPublicCertificateToFileCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit ExportPublicCertificateToFileCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;

private:
    // Helper methods for certificate processing
    QJsonObject getSimpleCertificateInfo(const QFileInfo &info, const DapCertificateType::DirType& dirType);
    DapCertificateType::AccessKeyType getAccessKeyType(const QString &certFilePath);
};

#endif // EXPORTPUBLICCERTIFICATETOFILECOMMAND_H 