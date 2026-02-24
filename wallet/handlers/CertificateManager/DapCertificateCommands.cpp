#include "DapCertificateCommands.h"

DapCertificateCommands* DapCertificateCommands::instance()
{
    static DapCertificateCommands s_instance;
    return &s_instance;
}

std::string DapCertificateCommands::commandToString(DapCertificateCommands::Commands command)
{
    switch(command)
    {
    case UnknownCommand: return "UnknownCommand";
    case GetSertificateList: return "GetSertificateList";
    case CreateCertificate: return "CreateCertificate";
    case DumpCertifiacate: return "DumpCertifiacate";
    case ImportCertificate: return "ImportCertificate";
    case ExportPublicCertificateToFile: return "ExportPublicCertificateToFile";
    case ExportPublicCertificateToFileDirect: return "ExportPublicCertificateToFileDirect";
    case ExportPublicCertificateToMempool: return "ExportPublicCertificateToMempool";
    case AddSignatureToCertificate: return "AddSignatureToCertificate";
    case DeleteCertificate: return "DeleteCertificate";
    case UpdateCertificateList: return "UpdateCertificateList";
    case PkeyShow: return "PkeyShow";
    case MoveCertificate: return "MoveCertificate";
    default: return "UnknownCommand";
    }
}
