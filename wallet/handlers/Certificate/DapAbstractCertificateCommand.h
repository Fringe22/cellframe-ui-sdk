#ifndef DAPABSTRACTCERTIFICATECOMMAND_H
#define DAPABSTRACTCERTIFICATECOMMAND_H

#include "DapAbstractCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>

/**
 * @brief Base class for all certificate management commands
 *
 * This abstract class provides common functionality for certificate operations
 * while maintaining compatibility with Web3 and excluding NODE_URL dependency.
 * Each specific certificate command inherits from this class.
 */
class DapAbstractCertificateCommand : public DapAbstractCommand
{
public:
    explicit DapAbstractCertificateCommand(const std::string& name);

protected:
    // Common helper methods
    DapJsonObject parseCommonParams(const DapJsonObject& args);
    DapJsonObject createSuccessResult(const DapJsonValue& data);
    DapJsonObject createErrorResult(const std::string& errorMessage);

    // Validation methods
    bool isValidCertName(const std::string& certName);
    bool validateCreateParams(const DapJsonObject& params, std::string& errorMessage);
    std::string getToolsPath() const
    {
        return {};
    }

    // Node communication method
    std::string requestToNode(const std::string& command);

    static std::string statusOK() { return "OK"; }
    static std::string statusFAIL() { return "FAIL"; }
};

#endif // DAPABSTRACTCERTIFICATECOMMAND_H
