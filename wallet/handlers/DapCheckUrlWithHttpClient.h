#pragma once

#include "DapAbstractCommand.h"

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
     */
    explicit DapCheckUrlWithHttpClient(const std::string& asServicename);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    /**
     * @brief Create success response with version
     * @param version Version string
     * @return JSON response
     */
    DapJsonValue createSuccessResponse(const std::string& version) const;

    /**
     * @brief Create error response
     * @param errorMessage Error message
     * @return JSON response
     */
    DapJsonValue createErrorResponse(const std::string& errorMessage) const;

    /**
     * @brief Extract version from URL
     * @param url URL string
     * @return Version string or empty if not found
     */
    std::string extractVersionFromUrl(const std::string& url) const;
};
