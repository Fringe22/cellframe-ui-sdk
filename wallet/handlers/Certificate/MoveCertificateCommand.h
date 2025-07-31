#ifndef MOVECERTIFICATECOMMAND_H
#define MOVECERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to move a certificate
 * 
 * This command moves a certificate to a different location.
 * It corresponds to DapCertificateCommands::MoveCertificate.
 */
class MoveCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit MoveCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    // Main command handler
    QVariant respondToClient(const QVariant &args) override;

private:
    // Validation method for move certificate parameters
    bool validateMoveParams(const QVariantMap &params, QString &errorMessage);
};

#endif // MOVECERTIFICATECOMMAND_H 