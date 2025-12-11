#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>
#include <QByteArray>

/**
 * @brief Mock base class for testing transaction commands
 * 
 * Provides isolated testing of preparationJson() logic without
 * actual SDK calls.
 */
class MockTransactionCommand : public QObject
{
    Q_OBJECT

public:
    explicit MockTransactionCommand(QObject* parent = nullptr) : QObject(parent) {}

    // Test helper to validate required parameters
    static bool hasRequiredParam(const QVariantMap& params, const QString& key)
    {
        return params.contains(key) && !params.value(key).toString().isEmpty();
    }

    // Test helper to validate network parameter
    static bool isValidNetwork(const QString& network)
    {
        static const QStringList validNetworks = {
            "Backbone", "KelVPN", "riemann", "raiden", "mileena", "subzero"
        };
        return validNetworks.contains(network);
    }

    // Test helper to validate wallet address format
    static bool isValidWalletAddress(const QString& address)
    {
        // Basic validation: starts with expected prefix and has minimum length
        return address.length() >= 50 && 
               (address.startsWith("Rj") || address.startsWith("0x"));
    }

    // Test helper to validate amount format
    static bool isValidAmount(const QString& amount)
    {
        bool ok;
        double value = amount.toDouble(&ok);
        return ok && value >= 0;
    }

    // Test helper to validate token ticker
    static bool isValidToken(const QString& token)
    {
        static const QStringList validTokens = {
            "CELL", "KEL", "tCELL", "tKEL", "tMIL"
        };
        return validTokens.contains(token) || token.length() <= 10;
    }

    // Test helper to create error JSON response
    static QByteArray createErrorJson(const QString& error)
    {
        return QString(R"({"error":"%1"})").arg(error).toUtf8();
    }

    // Test helper to create success JSON response
    static QByteArray createSuccessJson(const QString& txHash)
    {
        return QString(R"({"tx_hash":"%1","status":"ok"})").arg(txHash).toUtf8();
    }
};

