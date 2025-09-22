#ifndef DAPABSTRACTCERTIFICATECOMMAND_H
#define DAPABSTRACTCERTIFICATECOMMAND_H

#include "DapAbstractCommand.h"
#include "Helpers/CommandKeys.h"

/**
 * @brief Base class for all certificate management commands
 * 
 * This abstract class provides common functionality for certificate operations
 * while maintaining compatibility with Web3 and excluding NODE_URL dependency.
 * Each specific certificate command inherits from this class.
 */
class DapAbstractCertificateCommand : public DapAbstractCommand
{
    Q_OBJECT
    
public:
    explicit DapAbstractCertificateCommand(const QString &asServiceName, QObject *parent = nullptr);

protected:    
    // Common helper methods
    QVariantMap parseCommonParams(const QVariantMap &args);
    QJsonObject createSuccessResult(const QVariant &data);
    QJsonObject createErrorResult(const QString &errorMessage);
    QJsonObject createWeb3Result(const QVariant &data, const QVariantMap &params);
    
    // Validation methods
    bool isValidCertName(const QString &certName);
    bool validateCreateParams(const QVariantMap &params, QString &errorMessage);
    QString getToolsPath() const 
    { 
        return QString(); // Tools path ignored per current implementation
    }
    
    // Node communication method
    QString requestToNode(const QString& command);
    
    static QString statusOK() { return QString("OK"); }
    static QString statusFAIL() { return QString("FAIL"); }
private:
    bool isWeb3Request(const QVariantMap &params) const;
};

#endif // DAPABSTRACTCERTIFICATECOMMAND_H 
