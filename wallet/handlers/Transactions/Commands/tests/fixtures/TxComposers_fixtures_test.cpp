#include <QtTest/QtTest>
#include <QVariantMap>
#include <QJsonDocument>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"

/**
 * @brief Fixture tests for Transaction Composers
 * 
 * Tests with predefined test data fixtures
 */
class TxComposersFixtures : public QObject
{
    Q_OBJECT

private:
    // Test fixtures
    QVariantMap createBackboneTransferFixture()
    {
        QVariantMap params;
        params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
        params[Dap::KeysParam::WALLET_ADDRESS] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params[Dap::KeysParam::ADDR_TO] = "Rj7J7MjNgdr8DX5EB4cG1mouvXqqHDfa4kzXw9TwmBSwwNKRnG11w9Pqgye2XVwwaWcdcVWpoGLMMAZXNqi7HTfQDVmp3CjVTqETZie7";
        params[Dap::KeysParam::AMOUNT] = "100.5";
        params[Dap::KeysParam::TOKEN_TICKER] = "CELL";
        params[Dap::KeysParam::FEE] = "1000000000000000";
        params[Dap::KeysParam::NODE_URL] = "https://node.cellframe.net:8079";
        return params;
    }

    QVariantMap createKelVPNTransferFixture()
    {
        QVariantMap params;
        params[Dap::KeysParam::NETWORK_NAME] = "KelVPN";
        params[Dap::KeysParam::WALLET_ADDRESS] = "Rj7J7MiX2bWy8sNyY55eNdUgNwp5AEERxW5N8mVKybe7RzxcvtYyA5duV6tC33DunPSatKe6YDhRPF32VzDsQWVrCbtGgiBUDAbpmhJM";
        params[Dap::KeysParam::ADDR_TO] = "Rj7J7MjNgdr8DX5EB4cG1mouvXqqHDfa4kzXw9TwmBSwwNKRnG11w9Pqgye2XVwwaWcdcVWpoGLMMAZXNqi7HTfQDVmp3CjVTqETZie7";
        params[Dap::KeysParam::AMOUNT] = "50";
        params[Dap::KeysParam::TOKEN_TICKER] = "KEL";
        params[Dap::KeysParam::FEE] = "1000000000000000";
        params[Dap::KeysParam::NODE_URL] = "https://node.kelvpn.com:8079";
        return params;
    }

    QVariantMap createMinimalFixture()
    {
        QVariantMap params;
        params[Dap::KeysParam::NETWORK_NAME] = "Backbone";
        params[Dap::KeysParam::WALLET_ADDRESS] = "test_wallet";
        params[Dap::KeysParam::AMOUNT] = "1";
        return params;
    }

private slots:
    void initTestCase()
    {
        qDebug() << "=== Transaction Composers Fixture Tests ===";
    }

    void test_backboneTransferFixture()
    {
        auto fixture = createBackboneTransferFixture();
        
        QCOMPARE(fixture[Dap::KeysParam::NETWORK_NAME].toString(), QString("Backbone"));
        QCOMPARE(fixture[Dap::KeysParam::TOKEN_TICKER].toString(), QString("CELL"));
        QVERIFY(!fixture[Dap::KeysParam::WALLET_ADDRESS].toString().isEmpty());
        QVERIFY(!fixture[Dap::KeysParam::ADDR_TO].toString().isEmpty());
    }

    void test_kelVPNTransferFixture()
    {
        auto fixture = createKelVPNTransferFixture();
        
        QCOMPARE(fixture[Dap::KeysParam::NETWORK_NAME].toString(), QString("KelVPN"));
        QCOMPARE(fixture[Dap::KeysParam::TOKEN_TICKER].toString(), QString("KEL"));
    }

    void test_minimalFixture()
    {
        auto fixture = createMinimalFixture();
        
        QCOMPARE(fixture.size(), 3);
        QVERIFY(fixture.contains(Dap::KeysParam::NETWORK_NAME));
        QVERIFY(fixture.contains(Dap::KeysParam::WALLET_ADDRESS));
        QVERIFY(fixture.contains(Dap::KeysParam::AMOUNT));
    }

    void test_fixtureToJson()
    {
        auto fixture = createBackboneTransferFixture();
        
        QJsonObject jsonObj;
        for(auto it = fixture.begin(); it != fixture.end(); ++it)
        {
            jsonObj[it.key()] = QJsonValue::fromVariant(it.value());
        }
        
        QJsonDocument doc(jsonObj);
        QByteArray json = doc.toJson();
        
        QVERIFY(!json.isEmpty());
        QVERIFY(json.contains("Backbone"));
    }

    void test_fixtureModification()
    {
        auto fixture = createBackboneTransferFixture();
        QString originalAmount = fixture[Dap::KeysParam::AMOUNT].toString();
        
        fixture[Dap::KeysParam::AMOUNT] = "200";
        
        QVERIFY(fixture[Dap::KeysParam::AMOUNT].toString() != originalAmount);
        QCOMPARE(fixture[Dap::KeysParam::AMOUNT].toString(), QString("200"));
    }
};

QTEST_APPLESS_MAIN(TxComposersFixtures)
#include "TxComposers_fixtures_test.moc"

