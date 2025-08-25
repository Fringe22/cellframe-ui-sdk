#ifndef EXPORTPUBLICCERTIFICATETOFILEDIRECTCOMMAND_H
#define EXPORTPUBLICCERTIFICATETOFILEDIRECTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "DapCertificateInterface.h"
#include "CertificateManager/DapCertificateType.h"

#include <QFileInfo>

extern "C" {
#include "dap_cert.h"
}

class ExportPublicCertificateToFileDirectCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit ExportPublicCertificateToFileDirectCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;

private:
    DapCertificateType::AccessKeyType getAccessKeyType(const QString &certFilePath);
    QString exportPublicCertificateToFileDirect(const QString &sourceCertPath, const QString &newCertName, const QString &targetDirectory);
};

#endif // EXPORTPUBLICCERTIFICATETOFILEDIRECTCOMMAND_H
