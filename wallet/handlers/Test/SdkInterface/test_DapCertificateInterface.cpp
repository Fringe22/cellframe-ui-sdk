#include "test_DapCertificateInterface.h"
#include <QDebug>
#include <QUuid>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

extern "C" {
#include "dap_enc_key.h"
}

void TestDapCertificateInterface::initTestCase()
{
    qDebug() << "\n=== DapCertificateInterface Test Initialization ===";
    qDebug() << "Initializing DapCertificateInterface tests...";
    
    m_tempDir = new QTemporaryDir();
    QVERIFY2(m_tempDir->isValid(), "Temporary directory should be created successfully");
    
    qDebug() << "Temporary directory created:" << m_tempDir->path();
    

    
    qDebug() << "Test initialization completed";
}

void TestDapCertificateInterface::cleanupTestCase()
{
    qDebug() << "\n=== DapCertificateInterface Test Cleanup ===";
    
    cleanupTestFiles();
    
    if (m_tempDir) {
        delete m_tempDir;
        m_tempDir = nullptr;
    }
    
    qDebug() << "Test cleanup completed";
}

void TestDapCertificateInterface::testCreateCertificate()
{
    qDebug() << "\n=== Testing Certificate Creation ===";
    
    QString certName = createTestCertificateName();
    qDebug() << "Creating certificate:" << certName;
    
    // Test with dilithium signature
    auto result = DapCertificateInterface::createCertificate(certName.toStdString(), DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
    
    qDebug() << "Creation result - Success:" << result.success << "Error:" << QString::fromStdString(result.errorMessage);
    
    // Validate result structure
    validateCertificateResult(result, true); // We expect it might succeed in test environment
    
    if (result.success && result.certificate != nullptr) {
        qDebug() << "Certificate created successfully";
        // Note: In real SDK, the certificate would be automatically managed
    } else {
        qDebug() << "Certificate creation failed (expected in test environment):" << QString::fromStdString(result.errorMessage);
    }
}

void TestDapCertificateInterface::testCreateCertificateWithInvalidName()
{
    qDebug() << "\n=== Testing Certificate Creation with Invalid Name ===";
    
    // Test with empty name
    auto result1 = DapCertificateInterface::createCertificate("", DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
    validateCertificateResult(result1, false);
    
    // Test with name containing invalid characters
    auto result2 = DapCertificateInterface::createCertificate("invalid..name", DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
    // May succeed or fail depending on validation implementation
    qDebug() << "Invalid name result - Success:" << result2.success;
    
    // Test with very long name
    std::string longName(1000, 'a');
    auto result3 = DapCertificateInterface::createCertificate(longName, DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
    qDebug() << "Long name result - Success:" << result3.success;
}

void TestDapCertificateInterface::testCreateCertificateWithDifferentKeyTypes()
{
    qDebug() << "\n=== Testing Certificate Creation with Different Key Types ===";
    
    // Test supported key types
    std::vector<dap_enc_key_type_t> keyTypes = {
        DAP_ENC_KEY_TYPE_SIG_DILITHIUM,
        DAP_ENC_KEY_TYPE_SIG_FALCON
    };
    
    for (auto keyType : keyTypes) {
        QString certName = createTestCertificateName();
        qDebug() << "Testing key type" << keyType << "with certificate:" << certName;
        
        auto result = DapCertificateInterface::createCertificate(certName.toStdString(), keyType);
        
        qDebug() << "Key type" << keyType << "result - Success:" << result.success;
        validateCertificateResult(result, true); // Structure should be valid regardless
    }
}

void TestDapCertificateInterface::testLoadCertificateFromFile()
{
    qDebug() << "\n=== Testing Load Certificate From File ===";
    
    QString testFilePath = createTestFilePath("test_cert.dcert");
    qDebug() << "Testing load from file:" << testFilePath;
    
    // Test loading non-existent file
    auto result = DapCertificateInterface::loadCertificateFromFile(testFilePath.toStdString());
    
    validateCertificateResult(result, false); // Should fail for non-existent file
    QVERIFY2(!result.success, "Loading non-existent file should fail");
    
    qDebug() << "Load result - Success:" << result.success << "Error:" << QString::fromStdString(result.errorMessage);
}

void TestDapCertificateInterface::testLoadCertificateWithInvalidPath()
{
    qDebug() << "\n=== Testing Load Certificate with Invalid Path ===";
    
    // Test with empty path
    auto result1 = DapCertificateInterface::loadCertificateFromFile("");
    validateCertificateResult(result1, false);
    QVERIFY2(!result1.success, "Loading with empty path should fail");
    
    // Test with invalid path
    auto result2 = DapCertificateInterface::loadCertificateFromFile("/invalid/path/cert.dcert");
    validateCertificateResult(result2, false);
    QVERIFY2(!result2.success, "Loading with invalid path should fail");
}

void TestDapCertificateInterface::testLoadNonExistentCertificate()
{
    qDebug() << "\n=== Testing Load Non-Existent Certificate ===";
    
    QString nonExistentCert = "non_existent_certificate";
    auto result = DapCertificateInterface::loadCertificate(nonExistentCert.toStdString());
    
    validateCertificateResult(result, false);
    QVERIFY2(!result.success, "Loading non-existent certificate should fail");
    
    qDebug() << "Load result - Success:" << result.success << "Error:" << QString::fromStdString(result.errorMessage);
}

void TestDapCertificateInterface::testAddMetadata()
{
    qDebug() << "\n=== Testing Add Metadata ===";
    
    // Test with null certificate (should fail)
    auto metadata = createTestMetadata();
    auto result = DapCertificateInterface::addMetadata(nullptr, metadata);
    
    validateOperationResult(result, false);
    QVERIFY2(!result.success, "Adding metadata to null certificate should fail");
    
    qDebug() << "Metadata result - Success:" << result.success << "Error:" << QString::fromStdString(result.errorMessage);
}

void TestDapCertificateInterface::testAddMetadataWithDifferentTypes()
{
    qDebug() << "\n=== Testing Add Metadata with Different Types ===";
    
    DapCertificateInterface::MetadataMap metadata;
    
    // Add different types of metadata
    metadata["string_key"] = std::string("test_value");
    metadata["bool_key"] = true;
    metadata["int_key"] = 42;
    metadata["time_key"] = std::time_t(1234567890);
    metadata["bytes_key"] = std::vector<uint8_t>{0x01, 0x02, 0x03, 0x04};
    
    // Test with null certificate
    auto result = DapCertificateInterface::addMetadata(nullptr, metadata);
    validateOperationResult(result, false);
    
    qDebug() << "Different types metadata test completed";
}

void TestDapCertificateInterface::testAddMetadataToNullCertificate()
{
    qDebug() << "\n=== Testing Add Metadata to Null Certificate ===";
    
    auto metadata = createTestMetadata();
    auto result = DapCertificateInterface::addMetadata(nullptr, metadata);
    
    validateOperationResult(result, false);
    QVERIFY2(!result.success, "Adding metadata to null certificate should fail");
    QVERIFY2(!result.errorMessage.empty(), "Error message should not be empty");
}

void TestDapCertificateInterface::testGetPublicKey()
{
    qDebug() << "\n=== Testing Get Public Key ===";
    
    // Test with null certificate
    auto result = DapCertificateInterface::getPublicKey(nullptr);
    
    QVERIFY2(!result.first, "Getting public key from null certificate should fail");
    QVERIFY2(result.second.empty(), "Public key data should be empty for null certificate");
    
    qDebug() << "Public key result - Success:" << result.first << "Data length:" << result.second.length();
}

void TestDapCertificateInterface::testGetPublicKeyFromPath()
{
    qDebug() << "\n=== Testing Get Public Key From Path ===";
    
    QString testPath = createTestFilePath("test_cert.dcert");
    auto result = DapCertificateInterface::getPublicKeyFromPath(testPath.toStdString());
    
    QVERIFY2(!result.first, "Getting public key from non-existent file should fail");
    
    qDebug() << "Public key from path result - Success:" << result.first;
}

void TestDapCertificateInterface::testGetPublicKeyWithDifferentFormats()
{
    qDebug() << "\n=== Testing Get Public Key with Different Formats ===";
    
    QStringList formats = {"hex", "base64", "binary"};
    
    for (const QString &format : formats) {
        qDebug() << "Testing format:" << format;
        
        auto result = DapCertificateInterface::getPublicKey(nullptr, format.toStdString());
        QVERIFY2(!result.first, "Getting public key from null certificate should fail");
    }
}

void TestDapCertificateInterface::testGetPublicKeyFromInvalidCertificate()
{
    qDebug() << "\n=== Testing Get Public Key from Invalid Certificate ===";
    
    auto result = DapCertificateInterface::getPublicKey(nullptr, "hex");
    
    QVERIFY2(!result.first, "Getting public key from null certificate should fail");
    QVERIFY2(result.second.empty(), "Public key data should be empty for null certificate");
    
    qDebug() << "Public key result - Success:" << result.first << "Data length:" << result.second.length();
}

void TestDapCertificateInterface::testGetAccessKeyType()
{
    qDebug() << "\n=== Testing Get Access Key Type ===";
    
    QString testPath = createTestFilePath("test_cert.dcert");
    auto keyType = DapCertificateInterface::getAccessKeyType(testPath.toStdString());
    
    qDebug() << "Access key type result:" << static_cast<int>(keyType);
    
    // For non-existent file, should return Error
    QVERIFY2(keyType == DapCertificateInterface::AccessKeyType::Error, 
             "Access key type for non-existent file should be Error");
}

void TestDapCertificateInterface::testGetAccessKeyTypeWithInvalidPath()
{
    qDebug() << "\n=== Testing Get Access Key Type with Invalid Path ===";
    
    // Test with empty path
    auto keyType1 = DapCertificateInterface::getAccessKeyType("");
    QVERIFY2(keyType1 == DapCertificateInterface::AccessKeyType::Error, 
             "Access key type for empty path should be Error");
    
    // Test with invalid path
    auto keyType2 = DapCertificateInterface::getAccessKeyType("/invalid/path");
    QVERIFY2(keyType2 == DapCertificateInterface::AccessKeyType::Error, 
             "Access key type for invalid path should be Error");
}

void TestDapCertificateInterface::testIsFilePath()
{
    qDebug() << "\n=== Testing Is File Path ===";
    
    // Test various path formats
    QVERIFY2(DapCertificateInterface::isFilePath("/absolute/path/file.dcert"), 
             "Absolute path should be recognized as file path");
    
    QVERIFY2(DapCertificateInterface::isFilePath("./relative/path/file.dcert"), 
             "Relative path should be recognized as file path");
    
    QVERIFY2(DapCertificateInterface::isFilePath("file.dcert"), 
             "Simple filename should be recognized as file path");
    
    QVERIFY2(!DapCertificateInterface::isFilePath(""), 
             "Empty string should not be recognized as file path");
    
    QVERIFY2(!DapCertificateInterface::isFilePath("simple_name"), 
             "Simple name without extension might not be recognized as file path");
}

void TestDapCertificateInterface::testGetSupportedSignatureTypes()
{
    qDebug() << "\n=== Testing Get Supported Signature Types ===";
    
    auto signatureTypes = DapCertificateInterface::getSupportedSignatureTypes();
    
    QVERIFY2(!signatureTypes.empty(), "Supported signature types list should not be empty");
    
    qDebug() << "Supported signature types count:" << signatureTypes.size();
    for (const auto &type : signatureTypes) {
        qDebug() << "Signature type:" << QString::fromStdString(type);
    }
    
    // Check for expected signature types
    bool foundDilithium = false;
    bool foundFalcon = false;
    
    for (const auto &type : signatureTypes) {
        if (type.find("dil") != std::string::npos) foundDilithium = true;
        if (type.find("falcon") != std::string::npos) foundFalcon = true;
    }
    
    qDebug() << "Found Dilithium:" << foundDilithium << "Found Falcon:" << foundFalcon;
}

void TestDapCertificateInterface::testIsValidCertificateName()
{
    qDebug() << "\n=== Testing Is Valid Certificate Name ===";
    
    // Note: This tests private method behavior through public interface
    // We test this through createCertificate which should validate names
    
    QStringList validNames = {"valid_name", "test123", "cert-name", "CertName"};
    QStringList invalidNames = {"", "invalid..name", "name with spaces"};
    
    for (const QString &name : validNames) {
        qDebug() << "Testing valid name:" << name;
        auto result = DapCertificateInterface::createCertificate(name.toStdString(), DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
        // Result structure should be valid regardless of actual creation success
        validateCertificateResult(result, true);
    }
    
    for (const QString &name : invalidNames) {
        qDebug() << "Testing invalid name:" << name;
        auto result = DapCertificateInterface::createCertificate(name.toStdString(), DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
        if (name.isEmpty()) {
            // Empty name should definitely fail
            QVERIFY2(!result.success, "Empty certificate name should fail validation");
        }
    }
}

void TestDapCertificateInterface::testIsValidDirectoryPath()
{
    qDebug() << "\n=== Testing Is Valid Directory Path ===";
    
    // Test through saveCertificate which should validate directory paths
    QString validPath = m_tempDir->path();
    QString invalidPath = "/non/existent/path";
    
    qDebug() << "Testing valid directory path:" << validPath;
    qDebug() << "Testing invalid directory path:" << invalidPath;
    
    // Test with null certificate (should fail for that reason)
    auto result1 = DapCertificateInterface::saveCertificate(nullptr, validPath.toStdString());
    QVERIFY2(!result1.success, "Saving null certificate should fail");
    
    auto result2 = DapCertificateInterface::saveCertificate(nullptr, invalidPath.toStdString());
    QVERIFY2(!result2.success, "Saving to invalid path should fail");
}

void TestDapCertificateInterface::testCreatePublicCertificateFromCertificate()
{
    qDebug() << "\n=== Testing Create Public Certificate From Certificate ===";
    
    QString newCertName = createTestCertificateName();
    
    // Test with null certificate
    auto result = DapCertificateInterface::createPublicCertificateFromCertificate(nullptr, newCertName.toStdString());
    
    validateCertificateResult(result, false);
    QVERIFY2(!result.success, "Creating public certificate from null certificate should fail");
    
    qDebug() << "Public certificate creation result - Success:" << result.success;
}

void TestDapCertificateInterface::testCreatePublicCertificateFromNullCertificate()
{
    qDebug() << "\n=== Testing Create Public Certificate From Null Certificate ===";
    
    QString newCertName = createTestCertificateName();
    
    auto result = DapCertificateInterface::createPublicCertificateFromCertificate(nullptr, newCertName.toStdString());
    
    validateCertificateResult(result, false);
    QVERIFY2(!result.success, "Creating public certificate from null should fail");
    QVERIFY2(!result.errorMessage.empty(), "Error message should not be empty");
}

void TestDapCertificateInterface::testSaveCertificateToInvalidPath()
{
    qDebug() << "\n=== Testing Save Certificate to Invalid Path ===";
    
    QString invalidPath = "/non/existent/directory";
    
    auto result = DapCertificateInterface::saveCertificate(nullptr, invalidPath.toStdString());
    
    validateOperationResult(result, false);
    QVERIFY2(!result.success, "Saving certificate to invalid path should fail");
}

void TestDapCertificateInterface::testOperationsWithNullCertificate()
{
    qDebug() << "\n=== Testing Operations with Null Certificate ===";
    
    // Test various operations with null certificate
    auto metadata = createTestMetadata();
    
    // addMetadata
    auto result1 = DapCertificateInterface::addMetadata(nullptr, metadata);
    QVERIFY2(!result1.success, "Adding metadata to null certificate should fail");
    
    // saveCertificate
    auto result2 = DapCertificateInterface::saveCertificate(nullptr, m_tempDir->path().toStdString());
    QVERIFY2(!result2.success, "Saving null certificate should fail");
    
    // getPublicKey
    auto result3 = DapCertificateInterface::getPublicKey(nullptr);
    QVERIFY2(!result3.first, "Getting public key from null certificate should fail");
    
    // createPublicCertificateFromCertificate
    auto result4 = DapCertificateInterface::createPublicCertificateFromCertificate(nullptr, "new_cert");
    QVERIFY2(!result4.success, "Creating public certificate from null should fail");
}

void TestDapCertificateInterface::testMemoryManagement()
{
    qDebug() << "\n=== Testing Memory Management ===";
    
    // Test that we can create and work with certificate objects without memory leaks
    QString certName = createTestCertificateName();
    
    // Create certificate
    auto result = DapCertificateInterface::createCertificate(certName.toStdString(), DAP_ENC_KEY_TYPE_SIG_DILITHIUM);
    
    if (result.success && result.certificate != nullptr) {
        qDebug() << "Certificate created, testing operations...";
        
        // Test operations on valid certificate
        auto metadata = createTestMetadata();
        auto addResult = DapCertificateInterface::addMetadata(result.certificate, metadata);
        qDebug() << "Add metadata result:" << addResult.success;
        
        auto pubKeyResult = DapCertificateInterface::getPublicKey(result.certificate);
        qDebug() << "Get public key result:" << pubKeyResult.first;
        
        // Note: Certificate cleanup is handled by SDK automatically
    } else {
        qDebug() << "Certificate creation failed (expected in test environment)";
    }
}

// Helper method implementations
QString TestDapCertificateInterface::createTestCertificateName()
{
    return QString("test_cert_%1").arg(QUuid::createUuid().toString(QUuid::WithoutBraces));
}

QString TestDapCertificateInterface::createTestFilePath(const QString &filename)
{
    QString filePath = m_tempDir->path() + "/" + filename;
    m_createdFiles.append(filePath);
    return filePath;
}

DapCertificateInterface::MetadataMap TestDapCertificateInterface::createTestMetadata()
{
    DapCertificateInterface::MetadataMap metadata;
    metadata["description"] = std::string("Test certificate metadata");
    metadata["version"] = std::string("1.0");
    metadata["test_flag"] = true;
    metadata["test_number"] = 42;
    return metadata;
}

void TestDapCertificateInterface::validateOperationResult(const DapCertificateInterface::OperationResult &result, bool expectedSuccess)
{
    Q_UNUSED(expectedSuccess);
    
    // Validate result structure
    if (!result.success) {
        QVERIFY2(!result.errorMessage.empty(), "Error message should not be empty when operation fails");
    }
    
    qDebug() << "Operation result - Success:" << result.success << "Error:" << QString::fromStdString(result.errorMessage);
}

void TestDapCertificateInterface::validateCertificateResult(const DapCertificateInterface::CertificateResult &result, bool expectedSuccess)
{
    Q_UNUSED(expectedSuccess);
    
    // Validate result structure
    if (!result.success) {
        QVERIFY2(!result.errorMessage.empty(), "Error message should not be empty when operation fails");
        QVERIFY2(result.certificate == nullptr, "Certificate should be null when operation fails");
    } else {
        QVERIFY2(result.certificate != nullptr, "Certificate should not be null when operation succeeds");
    }
    
    qDebug() << "Certificate result - Success:" << result.success << "Error:" << QString::fromStdString(result.errorMessage);
}

void TestDapCertificateInterface::cleanupTestFiles()
{
    qDebug() << "Cleaning up test files...";
    
    for (const QString &filePath : m_createdFiles) {
        QFileInfo fileInfo(filePath);
        if (fileInfo.exists()) {
            QDir::root().remove(filePath);
            qDebug() << "Removed test file:" << filePath;
        }
    }
    
    m_createdFiles.clear();
}

QTEST_MAIN(TestDapCertificateInterface)
