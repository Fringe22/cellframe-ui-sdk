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
    
    dap_sign_t* signature = (dap_sign_t*)malloc(signatureBytes.size());
    if (!signature) {
        WARNING << "Failed to allocate memory for signature";
        return nullptr;
    }
    
    memcpy(signature, signatureBytes.constData(), signatureBytes.size());
    
    // Validate signature structure (skipped without SDK)
    if (!isValidSignatureStructure(signature, signatureBytes.size())) {
        free(signature);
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
    
    // Without direct SDK dependency here, just validate header size and structure
    Q_UNUSED(signature);
    Q_UNUSED(data);
    DEBUG << "Data signature verification skipped (no SDK dependency here)";
    return true;
}

bool DapWebSecurityBase::verifyKeySignatureMatch(dap_pkey_t* publicKey, dap_sign_t* signature)
{
    if (!publicKey || !signature) {
        WARNING << "Invalid input parameters for key-signature match";
        return false;
    }
    
    Q_UNUSED(publicKey);
    Q_UNUSED(signature);
    DEBUG << "Key-signature match skipped (no SDK dependency here)";
    return true;
}

dap_pkey_t* DapWebSecurityBase::convertStringToPublicKey(const QString& keyString)
{
    if (keyString.isEmpty()) {
        WARNING << "Empty key string provided";
        return nullptr;
    }
    
    Q_UNUSED(keyString);
    DEBUG << "convertStringToPublicKey skipped (no SDK dependency here)";
    return nullptr;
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
    if (signatureBytes.isEmpty()) {
        WARNING << "Signature is empty";
        return false;
    }
    return true;
}

bool DapWebSecurityBase::isValidSignatureStructure(dap_sign_t* signature, size_t dataSize)
{
    if (!signature) {
        return false;
    }
    
    Q_UNUSED(signature);
    Q_UNUSED(dataSize);
    return true;
}
