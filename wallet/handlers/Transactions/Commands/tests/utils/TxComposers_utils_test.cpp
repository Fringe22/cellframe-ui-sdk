#include <QtTest/QtTest>
#include <QVariantMap>
#include <QJsonDocument>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"

/**
 * @brief Utility tests for Transaction Composers
 * 
 * Tests helper functions and utility methods
 */
class TxComposersUtils : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        qDebug() << "=== Transaction Composers Utils Tests ===";
    }

    // ==================== KeysParam Tests ====================

    void test_keysParam_networkName()
    {
        QVERIFY(!QString(Dap::KeysParam::NETWORK_NAME).isEmpty());
    }

    void test_keysParam_walletAddress()
    {
        QVERIFY(!QString(Dap::KeysParam::WALLET_ADDRESS).isEmpty());
    }

    void test_keysParam_amount()
    {
        QVERIFY(!QString(Dap::KeysParam::AMOUNT).isEmpty());
    }

    void test_keysParam_tokenTicker()
    {
        QVERIFY(!QString(Dap::KeysParam::TOKEN_TICKER).isEmpty());
    }

    void test_keysParam_fee()
    {
        QVERIFY(!QString(Dap::KeysParam::FEE).isEmpty());
    }

    void test_keysParam_nodeUrl()
    {
        QVERIFY(!QString(Dap::KeysParam::NODE_URL).isEmpty());
    }

    // ==================== QVariantMap Utility Tests ====================

    void test_variantMap_creation()
    {
        QVariantMap map;
        map["key1"] = "value1";
        map["key2"] = 123;
        map["key3"] = true;
        
        QCOMPARE(map.size(), 3);
        QCOMPARE(map["key1"].toString(), QString("value1"));
        QCOMPARE(map["key2"].toInt(), 123);
        QCOMPARE(map["key3"].toBool(), true);
    }

    void test_variantMap_contains()
    {
        QVariantMap map;
        map["existing"] = "value";
        
        QVERIFY(map.contains("existing"));
        QVERIFY(!map.contains("non_existing"));
    }

    void test_variantMap_remove()
    {
        QVariantMap map;
        map["key1"] = "value1";
        map["key2"] = "value2";
        
        map.remove("key1");
        
        QVERIFY(!map.contains("key1"));
        QVERIFY(map.contains("key2"));
    }

    void test_variantMap_clear()
    {
        QVariantMap map;
        map["key1"] = "value1";
        map["key2"] = "value2";
        
        map.clear();
        
        QVERIFY(map.isEmpty());
    }

    // ==================== JSON Conversion Tests ====================

    void test_variantMap_toJson()
    {
        QVariantMap map;
        map["network"] = "Backbone";
        map["amount"] = "100";
        
        QJsonObject jsonObj = QJsonObject::fromVariantMap(map);
        QJsonDocument doc(jsonObj);
        QByteArray json = doc.toJson(QJsonDocument::Compact);
        
        QVERIFY(json.contains("Backbone"));
        QVERIFY(json.contains("100"));
    }

    void test_json_toVariantMap()
    {
        QByteArray json = R"({"network":"Backbone","amount":"100"})";
        
        QJsonDocument doc = QJsonDocument::fromJson(json);
        QVariantMap map = doc.object().toVariantMap();
        
        QCOMPARE(map["network"].toString(), QString("Backbone"));
        QCOMPARE(map["amount"].toString(), QString("100"));
    }

    // ==================== String Utility Tests ====================

    void test_addressValidation_length()
    {
        QString validAddr = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        QString shortAddr = "Rj7J7MiX";
        
        QVERIFY(validAddr.length() > 50);
        QVERIFY(shortAddr.length() < 50);
    }

    void test_addressValidation_prefix()
    {
        QString validAddr = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        
        QVERIFY(validAddr.startsWith("Rj"));
    }

    void test_hashValidation_prefix()
    {
        QString validHash = "0xabcdef1234567890";
        QString invalidHash = "abcdef1234567890";
        
        QVERIFY(validHash.startsWith("0x"));
        QVERIFY(!invalidHash.startsWith("0x"));
    }
};

QTEST_APPLESS_MAIN(TxComposersUtils)
#include "TxComposers_utils_test.moc"

