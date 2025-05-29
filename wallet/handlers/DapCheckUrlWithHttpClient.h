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
};