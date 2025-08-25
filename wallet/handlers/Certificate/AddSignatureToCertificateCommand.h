#ifndef ADDSIGNATURETOCERTIFICATECOMMAND_H
#define ADDSIGNATURETOCERTIFICATECOMMAND_H

#include "DapAbstractCertificateCommand.h"

class AddSignatureToCertificateCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit AddSignatureToCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;
};

#endif // ADDSIGNATURETOCERTIFICATECOMMAND_H 