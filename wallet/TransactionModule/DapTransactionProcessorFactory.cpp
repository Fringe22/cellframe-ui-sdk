#include "DapTransactionProcessorFactory.h"
#include "DapTransactionProcessor.h"
#include <QDebug>

DapTransactionProcessorFactory::DapTransactionProcessorFactory(QObject* parent)
    : QObject(parent)
{
    qDebug() << "DapTransactionProcessorFactory created";
}

void DapTransactionProcessorFactory::registerProcessor(
    const QStringList& commands,
    std::function<DapTransactionProcessor*()> creator)
{
    if (commands.size() != 2)
    {
        qWarning() << "Invalid commands list size for processor registration. Expected 2 commands (node and app)";
        return;
    }

    if (m_processorMap.contains(commands))
    {
        qWarning() << "Processor for commands" << commands << "already registered";
        return;
    }

    m_processorMap[commands] = creator;
    qDebug() << "Registered processor for commands:" << commands;
}

DapTransactionProcessor* DapTransactionProcessorFactory::getProcessorByCommands(
    DapDataManager* dataManager,
    const QStringList& commands)
{
    qDebug() << "Looking for processor with commands:" << commands;
    qDebug() << "Available processors:" << m_processorMap.keys();

    // Try to find exact match
    auto it = m_processorMap.find(commands);
    if (it != m_processorMap.end())
    {
        auto processor = it.value()();
        if (processor)
        {
            qDebug() << "Created processor for commands:" << commands;
        }
        else
        {
            qWarning() << "Failed to create processor for commands:" << commands;
        }
        return processor;
    }

    qWarning() << "No processor found for commands:" << commands;
    return nullptr;
}

DapTransactionProcessor* DapTransactionProcessorFactory::createProcessor(
    DapDataManager* dataManager,
    const QStringList& commands,
    const QVariantMap& params,
    std::function<void(const QVariant&)> callback)
{
    if (commands.size() != 2)
    {
        qWarning() << "Invalid commands list size. Expected 2 commands (node and app)";
        return nullptr;
    }

    auto processor = getProcessorByCommands(dataManager, commands);
    if (!processor)
        return nullptr;

    processor->processTransaction(commands[0], commands[1], params, callback);
    return processor;
}

