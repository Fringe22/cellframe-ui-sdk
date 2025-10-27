#include "DapTransactionProcessorFactory.h"
#include "DapTransactionProcessor.h"
#include <QDebug>

DapTransactionProcessorFactory::DapTransactionProcessorFactory(QObject* parent)
    : QObject(parent)
{
    qDebug() << "DapTransactionProcessorFactory created";
}

void DapTransactionProcessorFactory::registerProcessor(
    const QString& command,
    std::function<DapTransactionProcessor*()> creator)
{
    if (m_processorMap.contains(command))
    {
        qWarning() << "Processor for commands" << command << "already registered";
        return;
    }

    m_processorMap[command] = creator;
    qDebug() << "Registered processor for commands:" << command;
}

DapTransactionProcessor* DapTransactionProcessorFactory::getProcessorByCommand(const QString& command)
{
    qDebug() << "Looking for processor with commands:" << command;
    qDebug() << "Available processors:" << m_processorMap.keys();

    // Try to find exact match
    auto it = m_processorMap.find(command);
    if (it != m_processorMap.end())
    {
        auto processor = it.value()();
        if (processor)
        {
            qDebug() << "Created processor for commands:" << command;
        }
        else
        {
            qWarning() << "Failed to create processor for commands:" << command;
        }
        return processor;
    }

    qWarning() << "No processor found for commands:" << command;
    return nullptr;
}

DapTransactionProcessor* DapTransactionProcessorFactory::createProcessor(
    const QString& command,
    const QVariantMap& params,
    std::function<void(const QVariant&)> callback, bool isNoQueue)
{
    auto processor = getProcessorByCommand(command);
    if (!processor)
        return nullptr;

    processor->processTransaction(command, command, params, callback, isNoQueue);
    return processor;
}

