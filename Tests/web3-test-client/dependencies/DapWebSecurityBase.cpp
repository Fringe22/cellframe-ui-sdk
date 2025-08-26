#include "DapWebSecurityBase.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QDateTime>

#define DEBUG qDebug() << "[WebSecurityBase] [" << __func__ << "] "
#define WARNING qWarning() << "[WebSecurityBase] [" << __func__ << "] "

DapWebSecurityBase::DapWebSecurityBase(QObject *parent)
    : QObject{parent}
{
}

DapWebSecurityBase::~DapWebSecurityBase()
{
}

QByteArray DapWebSecurityBase::reconstructSignedData(const QMap<QString, QString>& dataMap)
{
    QStringList paramsList;
    
    // Convert all map entries to key=value pairs
    QStringList allParams;
    for (auto it = dataMap.begin(); it != dataMap.end(); ++it) {
        allParams << QString("%1=%2").arg(it.key(), it.value());
    }
    
    // Sort parameters for consistency
    allParams.sort();
    
    // Join all parameters
    QString result = allParams.join("&");
    
    // Convert to QByteArray
    return result.toUtf8();
}

dap_sign_t* DapWebSecurityBase::createSignatureFromBytes(const QByteArray& signatureBytes)
{
    if (!validateSignatureSize(signatureBytes)) {
        return nullptr;
    }
    
    dap_sign_t* signature = (dap_sign_t*)DAP_NEW_SIZE(sizeof(char), signatureBytes.size());
    if (!signature) {
        WARNING << "Failed to allocate memory for signature";
        return nullptr;
    }
    
    memcpy(signature, signatureBytes.constData(), signatureBytes.size());
    
    // Validate signature structure
    if (!isValidSignatureStructure(signature, signatureBytes.size())) {
        DAP_DELETE(signature);
        return nullptr;
    }
    
    return signature;
}

bool DapWebSecurityBase::verifyDataSignature(const QByteArray& data, dap_sign_t* signature)
{
    if (!signature || data.isEmpty()) {
        WARNING << "Invalid input parameters for signature verification";
        return false;
    }
    
    // Verify signature using dap_sign_verify
    int result = dap_sign_verify(signature, data.constData(), data.size());
    
    if (result != 0) {
        WARNING << "Signature verification failed with code:" << result;
        return false;
    }
    
    DEBUG << "Data signature verification successful";
    return true;
}

bool DapWebSecurityBase::verifyKeySignatureMatch(dap_pkey_t* publicKey, dap_sign_t* signature)
{
    if (!publicKey || !signature) {
        WARNING << "Invalid input parameters for key-signature match";
        return false;
    }
    
    // Compare public key with signature using dap_pkey_compare_with_sign
    bool matches = dap_pkey_compare_with_sign(publicKey, signature);
    
    if (!matches) {
        WARNING << "Public key does not match signature";
        return false;
    }
    
    DEBUG << "Public key matches signature";
    return true;
}

dap_pkey_t* DapWebSecurityBase::convertStringToPublicKey(const QString& keyString)
{
    if (keyString.isEmpty()) {
        WARNING << "Empty key string provided";
        return nullptr;
    }
    
    // Convert string to dap_pkey_t using dap_pkey_get_from_str
    QByteArray keyBytes = keyString.toUtf8();
    dap_pkey_t* publicKey = dap_pkey_get_from_str(keyBytes.constData());
    
    if (!publicKey) {
        WARNING << "Failed to convert string to public key:" << keyString.left(16) + "...";
        return nullptr;
    }
    
    DEBUG << "Successfully converted string to public key";
    return publicKey;
}

QString DapWebSecurityBase::generateSecureNonce()
{
    // Generate cryptographically secure random nonce
    quint64 randomValue = QRandomGenerator::global()->generate64();
    qint64 timestamp = QDateTime::currentMSecsSinceEpoch();
    
    QString nonce = QString("%1_%2").arg(timestamp).arg(randomValue, 0, 16);
    return nonce;
}

bool DapWebSecurityBase::validateSignatureSize(const QByteArray& signatureBytes)
{
    if (signatureBytes.size() < sizeof(dap_sign_hdr_t)) {
        WARNING << "Signature too small:" << signatureBytes.size() << "bytes, minimum required:" << sizeof(dap_sign_hdr_t);
        return false;
    }
    
    return true;
}

bool DapWebSecurityBase::isValidSignatureStructure(dap_sign_t* signature, size_t dataSize)
{
    if (!signature) {
        return false;
    }
    
    // Validate signature structure using DAP SDK
    if (!dap_sign_verify_size(signature, dataSize)) {
        WARNING << "Invalid signature structure";
        return false;
    }
    
    return true;
}
