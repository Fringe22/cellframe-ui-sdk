#pragma once

#include <QString>
#include <QByteArray>
#include <QVariantMap>
#include <functional>

/**
 * @brief Mock class for dap_chain_tx_compose SDK functions
 * 
 * This mock allows unit tests to:
 * - Verify SDK function calls
 * - Control return values
 * - Simulate success/failure scenarios
 */
class MockDapCompose
{
public:
    struct CallRecord
    {
        QString functionName;
        QVariantMap params;
    };

    static MockDapCompose& instance()
    {
        static MockDapCompose s_instance;
        return s_instance;
    }

    void reset()
    {
        m_calls.clear();
        m_nextResult = QByteArray();
        m_nextError = QString();
        m_shouldFail = false;
    }

    void setNextResult(const QByteArray& result)
    {
        m_nextResult = result;
        m_shouldFail = false;
    }

    void setNextError(const QString& error)
    {
        m_nextError = error;
        m_shouldFail = true;
    }

    void setShouldFail(bool fail)
    {
        m_shouldFail = fail;
    }

    // Record a function call
    void recordCall(const QString& functionName, const QVariantMap& params = {})
    {
        m_calls.append({functionName, params});
    }

    // Get mock result for tx_create
    QByteArray txCreate(const QVariantMap& params, QString& errorMessage)
    {
        recordCall("tx_create", params);
        if(m_shouldFail)
        {
            errorMessage = m_nextError.isEmpty() ? "Mock error" : m_nextError;
            return QByteArray();
        }
        return m_nextResult.isEmpty() ? createDefaultTxJson() : m_nextResult;
    }

    // Get mock result for tx_cond_create
    QByteArray txCondCreate(const QVariantMap& params, QString& errorMessage)
    {
        recordCall("tx_cond_create", params);
        if(m_shouldFail)
        {
            errorMessage = m_nextError.isEmpty() ? "Mock error" : m_nextError;
            return QByteArray();
        }
        return m_nextResult.isEmpty() ? createDefaultTxJson() : m_nextResult;
    }

    // Get mock result for order create
    QByteArray orderCreate(const QVariantMap& params, QString& errorMessage)
    {
        recordCall("order_create", params);
        if(m_shouldFail)
        {
            errorMessage = m_nextError.isEmpty() ? "Mock error" : m_nextError;
            return QByteArray();
        }
        return m_nextResult.isEmpty() ? createDefaultOrderJson() : m_nextResult;
    }

    // Get mock result for stake operations
    QByteArray stakeDelegate(const QVariantMap& params, QString& errorMessage)
    {
        recordCall("stake_delegate", params);
        if(m_shouldFail)
        {
            errorMessage = m_nextError.isEmpty() ? "Mock error" : m_nextError;
            return QByteArray();
        }
        return m_nextResult.isEmpty() ? createDefaultTxJson() : m_nextResult;
    }

    const QList<CallRecord>& calls() const { return m_calls; }
    int callCount() const { return m_calls.size(); }

    bool wasCalledWith(const QString& functionName) const
    {
        for(const auto& call : m_calls)
        {
            if(call.functionName == functionName)
            {
                return true;
            }
        }
        return false;
    }

    CallRecord lastCall() const
    {
        if(m_calls.isEmpty())
        {
            return {};
        }
        return m_calls.last();
    }

private:
    MockDapCompose() = default;

    QByteArray createDefaultTxJson() const
    {
        return R"({"tx_hash":"0x1234567890abcdef","status":"ok"})";
    }

    QByteArray createDefaultOrderJson() const
    {
        return R"({"order_hash":"0xabcdef1234567890","status":"ok"})";
    }

    QList<CallRecord> m_calls;
    QByteArray m_nextResult;
    QString m_nextError;
    bool m_shouldFail = false;
};


