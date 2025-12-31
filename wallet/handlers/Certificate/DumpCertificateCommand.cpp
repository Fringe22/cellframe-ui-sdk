#include "DumpCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "DapPathDefines.h"
#include "dap_cert_file.h"
#include "dap_binary_tree.h"
#include "dap_strfuncs.h"
#include "DapCertificateInterface.h"

#include <QDebug>
#include <QJsonDocument>
#include <QJsonArray>
#include "Factory/CommandRegistration.h"

DumpCertificateCommand::DumpCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[DumpCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant DumpCertificateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    
    QString status = statusOK();
    QString errorMessage;
    
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    QString categoryCert = paramsMap.value(Dap::KeysParam::CATEGORY_CERT).toString();
    
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    QString resolvedPath = resolveCertificatePath(certName, certPath, categoryCert);

    qDebug() << "[DumpCertificateCommand] Dumping certificate:" << certName << "from path:" << resolvedPath;
    
    QJsonObject result;
    result.insert(Dap::CertKeys::FILE_PATH, resolvedPath);
    result.insert(Dap::CertKeys::DIRECTORY, paramsMap.value(Dap::KeysParam::DIRECTORY).toString());

    dap_cert_t* certFile = dap_cert_file_load(qPrintable(resolvedPath));
    
    if (certFile == nullptr) {
        status = statusFAIL();
        errorMessage = "Certificate does not exist";
        result.insert(Dap::CertKeys::NAME, certName);
    }
    else
    {
        auto publicKey = DapCertificateInterface::getPublicKeyHash(certFile);
        if(!publicKey.empty())
        {
            result.insert(Dap::CertKeys::PUBLIC_KEY, QString::fromStdString(publicKey));
        }

        result.insert(Dap::CertKeys::NAME, QJsonValue::fromVariant(QString(certFile->name)));
        result.insert(Dap::CertKeys::SIGNATURE, QJsonValue::fromVariant(QString(dap_sign_type_to_str( dap_sign_type_from_key_type(certFile->enc_key->type) ))));
        result.insert(Dap::CertKeys::PRIVATE_KEY_SIZE, QJsonValue::fromVariant(QVariant::fromValue(certFile->enc_key->priv_key_data_size)));
        result.insert(Dap::CertKeys::PUBLIC_KEY_SIZE, QJsonValue::fromVariant(QVariant::fromValue(certFile->enc_key->pub_key_data_size)));
        
        size_t l_meta_items_cnt = dap_binary_tree_count(certFile->metadata);
        result.insert(Dap::CertKeys::META_SECTION_COUNT, QJsonValue::fromVariant(QVariant::fromValue(l_meta_items_cnt)));
        result.insert(Dap::CertKeys::SIGNATURE_CHAIN_SIZE, QJsonValue::fromVariant(QVariant::fromValue(dap_cert_count_cert_sign (certFile))));
        
        QJsonArray metadata;

        auto metaMap = DapCertificateInterface::getMetadata(certFile);
        if(!metaMap.empty())
        {
            for(const auto& [key, value] : metaMap)
            {
                metadata.append(QJsonObject({
                    { Dap::CertKeys::METADATA_KEY, QString::fromStdString(key) },
                    { Dap::CertKeys::METADATA_VALUE, QString::fromStdString(value) }
                }));
            }
        }
        
        result.insert(Dap::CertKeys::METADATA, metadata);
        
        dap_cert_delete(certFile);
    }

    QJsonObject resultObj;
    
    if(status == statusOK())
    {
        resultObj.insert(RESULT_KEY, createSuccessResult(result));
    }
    else
    {
        resultObj.insert(ERROR_KEY, createErrorResult(errorMessage));
    }

    
    if (status == statusFAIL())
    {
        qWarning() << "[DumpCertificateCommand] Failed to dump certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[DumpCertificateCommand] Successfully dumped certificate:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QString DumpCertificateCommand::resolveCertificatePath(const QString &certName, const QString &certPath, const QString &categoryCert)
{
    QString path;
    
    if (!categoryCert.isEmpty())
    {
        if (categoryCert == Dap::CategoryCert::PRIVATE)
        {
            path = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR + "/" + certName + ".dcert";
        }
        else if (categoryCert == Dap::CategoryCert::USER_CERT)
        {
            path = certPath;
        }
        else
        {
            path = Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR + "/" + certName + ".dcert";
        }
    }
    else
    {
        if (!certPath.isEmpty())
        {
            path = certPath;
        }
        else
        {
            path = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR + "/" + certName + ".dcert";
        }
    }
    
    return path;
} 

REGISTER_COMMAND_READ(DumpCertificateCommand, "certificate")
