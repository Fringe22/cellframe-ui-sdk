#ifndef TEST_GET_SRV_DEX_ORDER_BOOK_COMMAND_H
#define TEST_GET_SRV_DEX_ORDER_BOOK_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexOrderBookCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexOrderBookCommand
 */
class TestGetSrvDexOrderBookCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicOrderBook();
    void testOrderBookWithDepth();
    void testWeb3Response();
    void testMissingPair();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexOrderBookCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexOrderBookCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_ORDER_BOOK_COMMAND_H













