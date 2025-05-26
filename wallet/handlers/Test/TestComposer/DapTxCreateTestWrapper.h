#ifndef DAP_TX_CREATE_TEST_WRAPPER_H
#define DAP_TX_CREATE_TEST_WRAPPER_H

#include <QObject>

template<typename BaseClass>
class DapTransactionTestWrapper : public BaseClass
{
public:
    explicit DapTransactionTestWrapper(const QString &asServiceName, QObject *parent = nullptr)
        : BaseClass(asServiceName, parent) {}

    QByteArray testPreparationJson(const QVariant &data, QString &errorMessage)
    {
        return this->preparationJson(data, errorMessage);
    }
};

#endif // DAP_TX_CREATE_TEST_WRAPPER_H 
