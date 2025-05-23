#include <QTest>
#include <QSignalSpy>
#include <QDebug>
#include "../../RequestValidator/SrvStake/DapSrvStakeListKeysRequest.h"
#include "test_DapSrvStakeListKeysRequest.h"

void TestDapSrvStakeListKeysRequest::initTestCase()
{
    qDebug() << "\n=== Test Initialization ===";
    qDebug() << "Base class constants:";
    qDebug() << "  DEFAULT_NETWORK:" << DEFAULT_NETWORK;
    qDebug() << "  DEFAULT_NODE_URL:" << DEFAULT_NODE_URL;
}

void TestDapSrvStakeListKeysRequest::simpleTest()
{
    qDebug() << "\n=== Simple Test ===";
    QVERIFY2(true, "This test should always pass");
}

void TestDapSrvStakeListKeysRequest::testRequestToNode_CompleteResponse()
{
    qDebug() << "\n=== Starting Test ===";

    QVariantMap params = getDefaultParams();
    qDebug() << "Default params:" << params;

    QVERIFY2(params.contains(Dap::KeysParam::NETWORK_NAME), "Network name parameter is missing");
    QVERIFY2(!params[Dap::KeysParam::NETWORK_NAME].toString().isEmpty(), "Network name is empty");
    
    QVERIFY2(params.contains(Dap::KeysParam::NODE_URL), "Node URL parameter is missing");
    QVERIFY2(!params[Dap::KeysParam::NODE_URL].toString().isEmpty(), "Node URL is empty");
    
    QVariant result = DapSrvStakeListKeysRequest().requestToNode(params);
    qDebug() << "Request completed, result type:" << result.typeName();
    
    QVERIFY2(result.isValid(), "Result is invalid");
    QVERIFY2(result.canConvert<QJsonObject>(), "Result cannot be converted to QJsonObject");
    auto jsonResult = result.toJsonObject();

    QVERIFY2(!jsonResult.isEmpty(), "Json is empty");
    QVERIFY2(jsonResult.contains("result"), "No result item");
    QJsonArray resultArray = jsonResult["result"].toArray();
    QVERIFY2(!resultArray.isEmpty(), "Result is empty");

    QJsonArray totalArray = resultArray.first().toArray();
    QVERIFY2(!totalArray.isEmpty(), "Total is empty");

    QJsonObject totalInfo = totalArray.last().toObject();
    QVERIFY2(totalInfo.contains("total_keys"), "total_keys");
    QVERIFY2(totalInfo.contains("total_weight_coins"), "total_weight_coins");
    QVERIFY2(totalInfo.contains("total_weight_str"), "total_weight_str");
    QVERIFY2(totalInfo.contains("total_effective_weight_coins"), "total_effective_weight_coins");
    QVERIFY2(totalInfo.contains("total_effective_weight"), "total_effective_weight");
    QVERIFY2(totalInfo.contains("key_delegating_min_value"), "key_delegating_min_value");
    QVERIFY2(totalInfo.contains("key_delegating_min_value_ticker"), "key_delegating_min_value_ticker");
    QVERIFY2(totalInfo.contains("each_validator_max_related_weight"), "each_validator_max_related_weight");

    if (totalArray.size() > 1) {
        QJsonObject keyInfo = totalArray[0].toObject();
        QVERIFY2(keyInfo.contains("pkey_hash"), "pkey_hash");
        QVERIFY2(keyInfo.contains("stake_value"), "stake_value");
        QVERIFY2(keyInfo.contains("effective_value"), "effective_value");
        QVERIFY2(keyInfo.contains("related_weight"), "related_weight");
        QVERIFY2(keyInfo.contains("tx_hash"), "tx_hash");
        QVERIFY2(keyInfo.contains("node_addr"), "node_addr");
        QVERIFY2(keyInfo.contains("sovereign_addr"), "sovereign_addr");
        QVERIFY2(keyInfo.contains("sovereign_tax"), "sovereign_tax");
    }
}

QTEST_MAIN(TestDapSrvStakeListKeysRequest)
