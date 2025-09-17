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

DumpCertificateCommand::DumpCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[DumpCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant DumpCertificateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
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
        
        if (l_meta_items_cnt) {
            dap_list_t *l_meta_list = dap_binary_tree_inorder_list(certFile->metadata);
            dap_list_t *l_meta_list_item = dap_list_first(l_meta_list);
            while (l_meta_list_item) {
                dap_cert_metadata_t *l_meta_item = (dap_cert_metadata_t *)l_meta_list_item->data;
                char *l_str = nullptr;
                QString key, value;
                int type = l_meta_item->type;
                int length = 0;
                
                switch (l_meta_item->type) {
                    case DAP_CERT_META_STRING:
                        if(l_meta_item->value && l_meta_item->length > 0) 
                        {
                            l_str = strndup((char *)l_meta_item->value, l_meta_item->length);
                            value = QString::fromUtf8(l_str);
                            free(l_str);
                            l_str = nullptr;
                        }
                        else 
                        {
                            value = QString();
                        }
                        key = l_meta_item->key ? QString::fromUtf8(l_meta_item->key) : QString();
                        length = l_meta_item->length;
                        break;
                    case DAP_CERT_META_INT:
                    case DAP_CERT_META_BOOL:
                        key = l_meta_item->key ? QString::fromUtf8(l_meta_item->key) : QString();
                        length = l_meta_item->length;
                        if(l_meta_item->value && l_meta_item->length > 0) 
                        {
                            // Interpret as little-endian integer stored in metadata
                            qint64 intVal = 0;
                            int copySize = qMin<int>(static_cast<int>(l_meta_item->length), static_cast<int>(sizeof(intVal)));
                            memcpy(&intVal, l_meta_item->value, copySize);
                            if(l_meta_item->type == DAP_CERT_META_BOOL) 
                            {
                                value = (intVal != 0) ? QStringLiteral("true") : QStringLiteral("false");
                            } 
                            else 
                            {
                                value = QString::number(intVal);
                            }
                        } 
                        else 
                        {
                            value = QString();
                        }
                        break;
                    default:
                        if(l_meta_item->value && l_meta_item->length > 0) 
                        {
                            l_str = DAP_NEW_Z_SIZE(char, l_meta_item->length * 2 + 1);
                            dap_bin2hex(l_str, l_meta_item->value, l_meta_item->length);
                            value = QString::fromLatin1(l_str);
                            DAP_DELETE(l_str);
                            l_str = nullptr;
                        } 
                        else 
                        {
                            value = QString();
                        }
                        key = l_meta_item->key ? QString::fromUtf8(l_meta_item->key) : QString();
                        length = l_meta_item->length;
                        break;
                }
                
                metadata.append(QJsonObject({
                    { Dap::CertKeys::METADATA_KEY, key },
                    { Dap::CertKeys::METADATA_TYPE, type },
                    { Dap::CertKeys::METADATA_LENGTH, length },
                    { Dap::CertKeys::METADATA_VALUE, value }
                }));
                
                l_meta_list_item = l_meta_list_item->next;
            }
            dap_list_free(l_meta_list);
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

    addWeb3Result(resultObj, paramsMap);
    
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
