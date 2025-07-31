#ifndef EXPORTPUBLICCERTIFICATETOMEMPOOLCOMMAND_H
#define EXPORTPUBLICCERTIFICATETOMEMPOOLCOMMAND_H

#include "DapAbstractCertificateCommand.h"

/**
 * @brief Command to export public certificate to mempool
 * 
 * This command exports a public certificate to the network mempool.
 * It corresponds to DapCertificateCommands::ExportPublicCertificateToMempool.
 */
class ExportPublicCertificateToMempoolCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit ExportPublicCertificateToMempoolCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;
};

#endif // EXPORTPUBLICCERTIFICATETOMEMPOOLCOMMAND_H 