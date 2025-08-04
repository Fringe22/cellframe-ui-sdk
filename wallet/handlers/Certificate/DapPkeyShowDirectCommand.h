#ifndef DAPPKEYSHOWDIRECTCOMMAND_H
#define DAPPKEYSHOWDIRECTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "DapCertificateInterface.h"
#include "dap_cert.h"

class DapPkeyShowDirectCommand : public DapAbstractCertificateCommand
{
    Q_OBJECT
    
public:
    explicit DapPkeyShowDirectCommand(const QString &asServiceName, QObject *parent = nullptr);
    
    QVariant respondToClient(const QVariant &args) override;

private:

    QString getPublicKeyDirect(const QString &certNameOrPath);
    bool isFilePath(const QString &input);
    dap_cert_t* loadCertificate(const QString &certNameOrPath, bool &isLoadedFromFile);
};

#endif // DAPPKEYSHOWDIRECTCOMMAND_H 
