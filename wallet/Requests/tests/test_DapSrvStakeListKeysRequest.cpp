#include <QTest>
#include <QSignalSpy>
#include "../DapSrvStakeListKeysRequest.h"
#include "test_DapSrvStakeListKeysRequest.h"


void TestDapSrvStakeListKeysRequest::testRequestToNode_CompleteResponse()
{
    // Arrange
    QVariantMap params = getDefaultParams();

    // Act
    QVariant result = DapSrvStakeListKeysRequest().requestToNode(params);
    QJsonObject jsonResult = result.toJsonObject();

    // Assert
    QVERIFY(!jsonResult.isEmpty());
    QVERIFY(jsonResult.contains("result"));
    
    QJsonArray resultArray = jsonResult["result"].toArray();
    QVERIFY(!resultArray.isEmpty());
    
    // Проверяем структуру ответа для total keys
    QJsonObject totalInfo = resultArray.first().toObject();
    QVERIFY(totalInfo.contains("total_keys"));
    QVERIFY(totalInfo.contains("total_weight_coins"));
    QVERIFY(totalInfo.contains("total_weight_str"));
    QVERIFY(totalInfo.contains("total_effective_weight_coins"));
    QVERIFY(totalInfo.contains("total_effective_weight"));
    QVERIFY(totalInfo.contains("key_delegating_min_value"));
    QVERIFY(totalInfo.contains("key_delegating_min_value_ticker"));
    QVERIFY(totalInfo.contains("each_validator_max_related_weight"));
    
    // Проверяем структуру ответа для keys
    if (resultArray.size() > 1) {
        QJsonObject keyInfo = resultArray[1].toObject();
        QVERIFY(keyInfo.contains("pkey_hash"));
        QVERIFY(keyInfo.contains("stake_value"));
        QVERIFY(keyInfo.contains("effective_value"));
        QVERIFY(keyInfo.contains("related_weight"));
        QVERIFY(keyInfo.contains("tx_hash"));
        QVERIFY(keyInfo.contains("node_addr"));
        QVERIFY(keyInfo.contains("sovereign_addr"));
        QVERIFY(keyInfo.contains("sovereign_tax"));
    }
}

QTEST_MAIN(TestDapSrvStakeListKeysRequest)
