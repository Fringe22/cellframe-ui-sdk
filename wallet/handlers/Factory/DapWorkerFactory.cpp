#include "DapWorkerFactory.h"

void DapWorkerFactory::registerWorker(const QString &name, Creator creator)
{
    if(!m_creators.contains(name))
    {
        m_creators[name] = std::move(creator);
    }
}

DapAbstractCommand *DapWorkerFactory::createWorker(const QString &name, QObject *parent, const QVariantList &extraArgs) const
{
    auto it = m_creators.find(name);
    if (it != m_creators.end()) {
        return it.value()(name, parent, extraArgs);
    }
    Q_ASSERT_X(false, "DapWorkerFactory", QString("%1 not found").arg(name).toStdString().c_str());
    return nullptr;
}

DapWorkerFactory::~DapWorkerFactory()
{
    qDebug() << "Factory destroyed.";
}
