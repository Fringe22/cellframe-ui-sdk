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
public:
    explicit ExportPublicCertificateToMempoolCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;
};

#endif // EXPORTPUBLICCERTIFICATETOMEMPOOLCOMMAND_H
