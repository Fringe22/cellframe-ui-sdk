#pragma once

#include "DapAbstractCommand.h"
#include "handlers/Factory/DapWorkerFactory.h"

/**
 * @brief DapCheckUrlWithHttpClient class
 * Checks URL using HttpClient instead of httplib
 */
class DapCheckUrlWithHttpClient : public DapAbstractCommand
{
public:
    /**
     * @brief Constructor
     * @param asServicename Service name
     * @param parent Parent object
     */
    DapCheckUrlWithHttpClient(const QString &asServicename, QObject *parent = nullptr);

public slots:
    /**
     * @brief Respond to client
     * @param args Arguments
     * @return Response
     */
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    /**
     * @brief Create success response with version
     * @param version Version string
     * @return JSON response
     */
    QVariant createSuccessResponse(const QString &version) const;

    /**
     * @brief Create error response
     * @param errorMessage Error message
     * @return JSON response
     */
    QVariant createErrorResponse(const QString &errorMessage) const;

    /**
     * @brief Extract version from URL
     * @param url URL string
     * @return Version string or empty if not found
     */
    QString extractVersionFromUrl(const QString &url) const;
};