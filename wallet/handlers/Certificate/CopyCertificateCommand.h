#ifndef COPYCERTIFICATECOMMAND_H
#define COPYCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

class CopyCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit CopyCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);

    QVariant respondToClient(const QVariant &args) override;

private:
    bool validateCopyParams(const QVariantMap &params, QString &errorMessage);
};

#endif // COPYCERTIFICATECOMMAND_H 