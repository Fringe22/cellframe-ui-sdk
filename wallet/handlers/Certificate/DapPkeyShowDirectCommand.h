#ifndef DAPPKEYSHOWDIRECTCOMMAND_H
#define DAPPKEYSHOWDIRECTCOMMAND_H

#include "DapAbstractCertificateCommand.h"
#include "DapCertificateInterface.h"
#include <string>

class DapPkeyShowDirectCommand : public DapAbstractCertificateCommand
{
public:
    explicit DapPkeyShowDirectCommand(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    std::string getPublicKeyDirect(const std::string& certNameOrPath);
};

#endif // DAPPKEYSHOWDIRECTCOMMAND_H
