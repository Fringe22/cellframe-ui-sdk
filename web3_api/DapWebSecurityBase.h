#ifndef DAPWEBSECURITYBASE_H
#define DAPWEBSECURITYBASE_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QByteArray>
#include <QStringList>

// Cellframe SDK includes
extern "C" {
    #include "dap_sign.h"
    #include "dap_enc_key.h"
    #include "dap_pkey.h"
    #include "dap_common.h"
}

/**
 * @brief Base class for Web3 security operations
 * Provides common functionality for signature creation and verification
 */
class DapWebSecurityBase : public QObject
{
    Q_OBJECT

public:
    explicit DapWebSecurityBase(QObject *parent = nullptr);
    virtual ~DapWebSecurityBase();

protected:
    // Common signature operations
    QByteArray reconstructSignedData(const QMap<QString, QString>& dataMap);
    dap_sign_t* createSignatureFromBytes(const QByteArray& signatureBytes);
    
    // Enhanced signature verification methods
    bool verifyDataSignature(const QByteArray& data, dap_sign_t* signature);
    bool verifyKeySignatureMatch(dap_pkey_t* publicKey, dap_sign_t* signature);
    dap_pkey_t* convertStringToPublicKey(const QString& keyString);
    
    // Utility methods
    QString generateSecureNonce();
    bool validateSignatureSize(const QByteArray& signatureBytes);

private:
    // Internal helpers
    bool isValidSignatureStructure(dap_sign_t* signature, size_t dataSize);
};

#endif // DAPWEBSECURITYBASE_H

