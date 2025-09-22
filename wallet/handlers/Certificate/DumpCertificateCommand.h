#ifndef DUMPCERTIFICATECOMMAND_H
#define DUMPCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to dump (display) certificate information
 * 
 * This command retrieves and displays certificate details from various locations.
 * It corresponds to DapCertificateCommands::DumpCertificate.
 */
class DumpCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit DumpCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;

private:
    QJsonObject parseCertificateInfo(const QString &certFilePath);
    QString resolveCertificatePath(const QString &certName, const QString &certPath, const QString &categoryCert);
};

#endif // DUMPCERTIFICATECOMMAND_H 