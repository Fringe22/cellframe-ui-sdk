#ifndef DAPGENERICMODELBASE_H
#define DAPGENERICMODELBASE_H

#include <QAbstractTableModel>
#include <QObject>
#include <QMetaType>

// Base Bridge class for Q_OBJECT support (MOC doesn't support template classes)
class DapGenericBridgeBase : public QObject
{
    Q_OBJECT

public:
    explicit DapGenericBridgeBase(QObject* parent = nullptr) : QObject(parent) {}

signals:
    void valueChanged(const QString& fieldName);
};

// Base Model class for Q_OBJECT support (MOC doesn't support template classes)
class DapGenericModelBase : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit DapGenericModelBase(QObject* parent = nullptr) : QAbstractTableModel(parent) {}

    // Properties for QML access
    Q_PROPERTY(int size READ size NOTIFY sizeChanged)
    Q_PROPERTY(int count READ count NOTIFY sizeChanged)

    // Virtual method for QML access to get object as QVariantMap
    Q_INVOKABLE virtual QVariantMap getObject(int index) const = 0;

    // Virtual methods for QML access to get item as QVariant
    Q_INVOKABLE virtual QVariant get(int index) = 0;
    Q_INVOKABLE virtual QVariant get(int index) const = 0;

    // Virtual methods for QML access to basic model operations
    Q_INVOKABLE virtual void clear() = 0;
    Q_INVOKABLE virtual bool isEmpty() const = 0;
    Q_INVOKABLE virtual int size() const = 0;
    Q_INVOKABLE virtual int count() const = 0;

signals:
    void sizeChanged();
    void sigSizeChanged(int newSize);
    void sigItemAdded(int itemIndex);
    void sigItemRemoved(int itemIndex);
    void sigItemChanged(int itemIndex);
};

#endif // DAPGENERICMODELBASE_H
