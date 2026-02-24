#ifndef DAPGENERICITEM_H
#define DAPGENERICITEM_H

#include <QString>
#include <QVariant>
#include <QVariantList>
#include <QMetaType>
#include <QHashFunctions>
#include <tuple>

// Base class for all generic items
class DapGenericItem
{
public:
    virtual ~DapGenericItem() = default;
    
    // Virtual methods that must be implemented by derived classes
    virtual QVariant getFieldValue(const QString& fieldName) const = 0;
    virtual bool setFieldValue(const QString& fieldName, const QVariant& value) = 0;
    
    // Virtual method to get field count
    virtual size_t getFieldCount() const = 0;
    
    // Virtual equality operator
    virtual bool operator==(const DapGenericItem& other) const = 0;
    
    // Virtual hash function for QHash support (optional, default returns 0)
    virtual size_t hashCode() const { return 0; }
};

// Global qHash function for DapGenericItem (enables QHash<Item, ...>)
inline size_t qHash(const DapGenericItem& item, size_t seed = 0)
{
    return item.hashCode() ^ seed;
}

// Template helper to extract field information from structs
template<typename T>
struct FieldExtractor
{
    static constexpr auto getFields() { return T::fields(); }
    static constexpr size_t getFieldCount() { return std::tuple_size_v<decltype(T::fields())>; }
};

// Helper template function to get field value by name
template<typename T>
QVariant getFieldValue(const T& item, const QString& fieldName)
{
    constexpr auto fieldTuple = T::fields();
    return getFieldValueImpl(item, fieldName, fieldTuple, 
                            std::make_index_sequence<std::tuple_size_v<decltype(fieldTuple)>>{});
}

// Helper template function to set field value by name
template<typename T>
bool setFieldValue(T& item, const QString& fieldName, const QVariant& value)
{
    constexpr auto fieldTuple = T::fields();
    return setFieldValueImpl(item, fieldName, value, fieldTuple,
                            std::make_index_sequence<std::tuple_size_v<decltype(fieldTuple)>>{});
}

// Implementation helpers for field access
template<typename T, size_t... I>
QVariant getFieldValueImpl(const T& item, const QString& fieldName, 
                         const auto& fieldTuple, std::index_sequence<I...>)
{
    QVariant result;
    ((std::get<I>(fieldTuple).first == fieldName ? 
      (result = QVariant::fromValue(item.*(std::get<I>(fieldTuple).second)), true) : false) || ...);
    return result;
}

template<typename T, size_t... I>
bool setFieldValueImpl(T& item, const QString& fieldName, const QVariant& value,
                     const auto& fieldTuple, std::index_sequence<I...>)
{
    bool found = false;
    ((std::get<I>(fieldTuple).first == fieldName ? 
      (setValue(item.*(std::get<I>(fieldTuple).second), value), found = true) : false) || ...);
    return found;
}

// Type-safe value setting
inline void setValue(QString& field, const QVariant& value)
{
    field = value.toString();
}

inline void setValue(qint64& field, const QVariant& value)
{
    field = value.toLongLong();
}

inline void setValue(int& field, const QVariant& value)
{
    field = value.toInt();
}

inline void setValue(bool& field, const QVariant& value)
{
    field = value.toBool();
}

inline void setValue(double& field, const QVariant& value)
{
    field = value.toDouble();
}

inline void setValue(QVariantList& field, const QVariant& value)
{
    field = value.toList();
}

inline void setValue(QVariantMap& field, const QVariant& value)
{
    field = value.toMap();
}

// Register the base type with Qt's meta-object system
Q_DECLARE_METATYPE(DapGenericItem)

#endif // DAPGENERICITEM_H 
