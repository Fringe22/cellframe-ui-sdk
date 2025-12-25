#ifndef TEST_GET_SRV_DEX_VOLUME_COMMAND_H
#define TEST_GET_SRV_DEX_VOLUME_COMMAND_H

#include <QTest>
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>

#include "../../SrvDex/DapGetSrvDexVolumeCommand.h"

/**
 * @brief Unit tests for DapGetSrvDexVolumeCommand
 */
class TestGetSrvDexVolumeCommand : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testBasicVolume();
    void testVolumeWithTimeRange();
    void testVolumeWithBucket();
    void testWeb3Response();
    void testMissingPair();
    void testValidParameters();

private:
    QVariantMap createDefaultTestData();
    QVariantMap createWeb3TestData();
    DapGetSrvDexVolumeCommand* createTestCommand(const QString &serviceName = "test_service");
    
    DapGetSrvDexVolumeCommand* m_testCommand;
};

#endif // TEST_GET_SRV_DEX_VOLUME_COMMAND_H













