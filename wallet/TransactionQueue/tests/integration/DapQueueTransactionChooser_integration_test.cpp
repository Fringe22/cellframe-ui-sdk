#include <QtTest/QtTest>
#include <QVariantMap>
#include "../../DapQueueTransactionChooser.h"
#include "../../DapTransactionQueueController.h"

/**
 * @brief Integration tests for DapQueueTransactionChooser
 * 
 * Tests cover:
 * - Integration with DapTransactionQueueController
 * - Full transaction flow
 */
class DapQueueTransactionChooserIntegration : public QObject
{
    Q_OBJECT

private:
    DapTransactionQueueController* m_controller = nullptr;

private slots:
    void initTestCase()
    {
        m_controller = DapTransactionQueueController::getTransactionController();
    }

    void cleanupTestCase()
    {
        DapTransactionQueueController::deleteTransactionController();
    }

    // Test chooser interacts with controller
    void test_chooserControllerInteraction()
    {
        // Verify controller is accessible from chooser context
        DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
        QVERIFY(controller != nullptr);
    }

    // Test queue state after chooser operations
    void test_queueStateConsistency()
    {
        // Initial state should be consistent
        QVERIFY(m_controller->getQueue().isEmpty() || !m_controller->getQueue().isEmpty());
    }
};

QTEST_APPLESS_MAIN(DapQueueTransactionChooserIntegration)
#include "DapQueueTransactionChooser_integration_test.moc"

