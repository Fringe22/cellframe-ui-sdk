#ifndef DAPCERTIFICATECOMMANDS_H
#define DAPCERTIFICATECOMMANDS_H

#include <string>

class DapCertificateCommands
{
public:
    static DapCertificateCommands* instance();

    enum Commands
    {
        UnknownCommand = 0,
        GetSertificateList,
        CreateCertificate,
        DumpCertifiacate,
        ImportCertificate,
        ExportPublicCertificateToFile,
        ExportPublicCertificateToFileDirect,
        ExportPublicCertificateToMempool,
        AddSignatureToCertificate,
        DeleteCertificate,
        UpdateCertificateList,
        PkeyShow,
        MoveCertificate
    };

    std::string commandToString(Commands command);

    static std::string serviceName() { return "DapCertificateManagerCommands"; }
    static std::string statusOK() { return "OK"; }
    static std::string statusFAIL() { return "FAIL"; }

protected:
    explicit DapCertificateCommands() {}
};

#endif // DAPCERTIFICATECOMMANDS_H
