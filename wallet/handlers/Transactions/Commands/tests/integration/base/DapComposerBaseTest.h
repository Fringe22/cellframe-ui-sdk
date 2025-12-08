#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include "DapBaseTestClass.h"

/**
 * @brief Base class for integration tests of transaction composers
 * 
 * Provides common test infrastructure and helper methods
 */
class DapComposerBaseTest : public DapBaseTestClass
{
    Q_OBJECT

public:
    explicit DapComposerBaseTest(QObject *parent = nullptr);
    virtual ~DapComposerBaseTest();

protected:
    const QString ADD_NETWORK = "KelVPN";
    const QString ADD_TOKEN = "KEL";
    const QString DEFAULT_ADDR_TO = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
    const QString ADD_ADDR_TO = "Rj7J7MjNgdr8DX5EB4cG1mouvXqqHDfa4kzXw9TwmBSwwNKRnG11w9Pqgye2XVwwaWcdcVWpoGLMMAZXNqi7HTfQDVmp3CjVTqETZie7";

    // Helper method to validate JSON error response
    void validateJsonErrorResponse(const QByteArray &result, const QString &errorMessage, const QString &expectedErrorKeyword = QString());
    
    // Helper method to validate error response (either JSON or errorMessage)
    void validateErrorResponse(const QByteArray &result, const QString &errorMessage, const QString &expectedErrorKeyword = QString());
};

