#ifndef DAPWEBSECURITYBASE_H
#define DAPWEBSECURITYBASE_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QByteArray>
#include <QStringList>

// Forward declarations to avoid hard SDK dependency here
extern "C" {
    typedef struct dap_sign dap_sign_t;
    typedef struct dap_sign_hdr dap_sign_hdr_t;
    typedef struct dap_pkey dap_pkey_t;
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
