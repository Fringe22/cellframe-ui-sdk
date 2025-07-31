#include "DumpCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "DapPathDefines.h"
#include "dap_cert_file.h"
#include "dap_binary_tree.h"
#include "dap_strfuncs.h"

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
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    // Extract parameters
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    QString categoryCert = paramsMap.value(Dap::KeysParam::CATEGORY_CERT).toString();
    
    // Validate certificate name
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    // Resolve certificate path based on category
    QString resolvedPath = resolveCertificatePath(certName, certPath, categoryCert);
    
    // Execute command - dump certificate (inline implementation)
    qDebug() << "[DumpCertificateCommand] Dumping certificate:" << certName << "from path:" << resolvedPath;
    
    QJsonObject result;
    result.insert("filePath", resolvedPath);
    
    dap_cert_t* certFile = dap_cert_file_load(qPrintable(resolvedPath));
    
    if (certFile == nullptr) {
        status = statusFAIL();
        errorMessage = "Certificate does not exist";
        result.insert("name", certName);
    }
    else
    {
        // Parse certificate file
        result.insert("name", QJsonValue::fromVariant(QString(certFile->name)));
        result.insert("signature", QJsonValue::fromVariant(QString(dap_sign_type_to_str( dap_sign_type_from_key_type(certFile->enc_key->type) ))));
        result.insert("privateKeySize", QJsonValue::fromVariant(QVariant::fromValue(certFile->enc_key->priv_key_data_size)));
        result.insert("publicKeySize", QJsonValue::fromVariant(QVariant::fromValue(certFile->enc_key->pub_key_data_size)));
        
        size_t l_meta_items_cnt = dap_binary_tree_count(certFile->metadata);
        result.insert("metaSectionCount", QJsonValue::fromVariant(QVariant::fromValue(l_meta_items_cnt)));
        result.insert("signatureChainSize", QJsonValue::fromVariant(QVariant::fromValue(dap_cert_count_cert_sign (certFile))));
        
        QJsonArray metadata;
        
        if (l_meta_items_cnt) {
            dap_list_t *l_meta_list = dap_binary_tree_inorder_list(certFile->metadata);
            dap_list_t *l_meta_list_item = dap_list_first(l_meta_list);
            while (l_meta_list_item) {
                dap_cert_metadata_t *l_meta_item = (dap_cert_metadata_t *)l_meta_list_item->data;
                char *l_str;
                QString key, value;
                int type = l_meta_item->type;
                int length = 0;
                
                switch (l_meta_item->type) {
                    case DAP_CERT_META_STRING:
                        l_str = strndup((char *)l_meta_item->value, l_meta_item->length);
                        
                        key = l_meta_item->key;
                        length = l_meta_item->length;
                        value = l_str;
                        
                        free(l_str);
                        break;
                    case DAP_CERT_META_INT:
                    case DAP_CERT_META_BOOL:
                        key = l_meta_item->key;
                        length = l_meta_item->length;
                        value = l_str;
                        break;
                    default:
                        l_str = l_meta_item->length ? DAP_NEW_Z_SIZE(char, l_meta_item->length * 2 + 1) : NULL;
                        dap_bin2hex(l_str, l_meta_item->value, l_meta_item->length);
                        key = l_meta_item->key;
                        length = l_meta_item->length;
                        value = l_str;
                        DAP_DELETE(l_str);
                        break;
                }
                
                metadata.append(QJsonObject({
                    { "key", key },
                    { "type", type },
                    { "length", length },
                    { "value", value }
                }));
                
                l_meta_list_item = l_meta_list_item->next;
            }
            dap_list_free(l_meta_list);
        }
        
        result.insert("metadata", metadata);
        
        dap_cert_delete(certFile);
    }
    
    // Prepare response
    QJsonObject resultObj;
    
    if (isWeb3)
    {
        // Web3 response format
        if (status == statusOK())
        {
            resultObj = createWeb3Result(result, paramsMap);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
            addWeb3Result(resultObj, paramsMap);
        }
    }
    else
    {
        // Standard response format
        if (status == statusOK())
        {
            resultObj = createSuccessResult(result);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
        }
        
        // Wrap in result object
        QJsonObject resultWrapper;
        resultWrapper.insert(RESULT_KEY, resultObj);
        resultObj = resultWrapper;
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
        // Default behavior - try standard certificate paths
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