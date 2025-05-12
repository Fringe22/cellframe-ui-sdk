#include "DapWarkerFactory.h"

void DapWarkerFactory::registerWorker(const QString &name, Creator creator)
{
    m_creators[name] = std::move(creator);
}

DapAbstractCommand *DapWarkerFactory::createWorker(const QString &name, QObject *parent, const QVariantList &extraArgs) const
{
    auto it = m_creators.find(name);
    if (it != m_creators.end()) {
        return it->second(name, parent, extraArgs);
    }
    Q_ASSERT_X(false, "DapWarkerFactory", QString("%1 not found").arg(name).toStdString().c_str());
    return nullptr;
}

DapWarkerFactory::~DapWarkerFactory()
{
    qDebug() << "Factory destroyed.";
}
