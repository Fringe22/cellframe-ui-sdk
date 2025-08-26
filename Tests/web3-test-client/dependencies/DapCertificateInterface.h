#ifndef DAPCERTIFICATEINTERFACE_H
#define DAPCERTIFICATEINTERFACE_H

#include <string>
#include <map>
#include <variant>
#include <vector>
#include <ctime>

// Forward declarations for DAP types (using our stubs)
#include "dap_stubs.h"

/**
 * @brief Simplified Certificate Interface for standalone compilation
 * This is a stub version for testing without full SDK
 */
class DapCertificateInterface
{
public:
    // Certificate access key types
    enum class AccessKeyType {
        Public = 0,
        PublicAndPrivate = 1,
        Error = -1
    };

    // Supported metadata value types
    using MetadataValue = std::variant<std::string, bool, int, std::time_t, std::vector<uint8_t>>;
    using MetadataMap = std::map<std::string, MetadataValue>;
    
    struct OperationResult {
        bool success = false;
        std::string error_message;
        std::string details;
        
        OperationResult() = default;
        OperationResult(bool success_val, const std::string& error = "", const std::string& details_val = "")
            : success(success_val), error_message(error), details(details_val) {}
        
        operator bool() const { return success; }
    };

    // Constructor
    DapCertificateInterface() = default;
    virtual ~DapCertificateInterface() = default;

    // Stub methods for testing (minimal implementation)
    static OperationResult createCertificate(const std::string& cert_name,
                                            const std::string& key_type = "sig_dil",
                                            const MetadataMap& metadata = {}) {
        // Stub implementation
        return OperationResult(true, "", "Certificate created (stub): " + cert_name);
    }

    static OperationResult loadCertificate(const std::string& cert_name,
                                         const std::string& cert_folder = "",
                                         AccessKeyType access_type = AccessKeyType::PublicAndPrivate) {
        // Stub implementation
        return OperationResult(true, "", "Certificate loaded (stub): " + cert_name);
    }

    static std::string getPublicKeyHex(const std::string& cert_name) {
        // Return dummy public key
        return "0x1234567890abcdef1234567890abcdef1234567890abcdef1234567890abcdef";
    }

    static OperationResult signData(const std::string& cert_name,
                                  const std::vector<uint8_t>& data,
                                  std::vector<uint8_t>& signature) {
        // Stub implementation - create dummy signature
        signature = {0xAA, 0xBB, 0xCC, 0xDD}; // Dummy signature
        return OperationResult(true, "", "Data signed (stub)");
    }

    static OperationResult verifySignature(const std::string& cert_name,
                                         const std::vector<uint8_t>& data,
                                         const std::vector<uint8_t>& signature) {
        // Stub implementation - always verify successfully
        return OperationResult(true, "", "Signature verified (stub)");
    }

    // Additional utility methods
    static bool isCertificateExists(const std::string& cert_name) {
        // Stub: assume all certificates exist
        return true;
    }

    static std::vector<std::string> listCertificates(const std::string& cert_folder = "") {
        // Return dummy certificate list
        return {"test_cert_1", "test_cert_2", "server_cert"};
    }

private:
    // Private implementation details (stubs)
    static OperationResult validateCertificateName(const std::string& name) {
        if (name.empty()) {
            return OperationResult(false, "Certificate name cannot be empty");
        }
        return OperationResult(true);
    }
};

#endif // DAPCERTIFICATEINTERFACE_H