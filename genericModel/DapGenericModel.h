#ifndef DAPGENERICMODEL_H
#define DAPGENERICMODEL_H

#include "DapGenericModelBase.h"
#include "DapGenericItem.h"
#include <QVariant>
#include <QHash>
#include <QByteArray>
#include <QMetaType>
#include <type_traits>
#include <tuple>
#include <functional>

// Helper function to get field ID by name
template<size_t... I>
int getFieldIdHelper(const auto& fields, const QString& fieldName, std::index_sequence<I...>)
{
    int result = -1;
    ((std::get<I>(fields).first == fieldName ? (result = I, true) : false) || ...);
    return result;
}

template<typename ItemStruct>
class DapGenericBridge : public DapGenericBridgeBase
{
    template<typename T> friend class DapGenericModel;

protected:
    struct Data
    {
        ItemStruct item;
        DapGenericBridge* bridge = nullptr;
    };

protected:
    Data* d;

protected:
    DapGenericBridge(Data* a_data);

public:
    DapGenericBridge(QObject* a_parent = nullptr);
    DapGenericBridge(const DapGenericBridge& a_src);
    DapGenericBridge(DapGenericBridge&& a_src);
    ~DapGenericBridge();

public:
    Q_INVOKABLE QVariant getValue(const QString& fieldName) const;
    Q_INVOKABLE void setValue(const QString& fieldName, const QVariant& value);

    QVariant operator[](const QString& fieldName) const;

    DapGenericBridge& operator=(const DapGenericBridge& a_src);
    DapGenericBridge& operator=(DapGenericBridge&& a_src);

private:
    static QVariant getFieldValue(const ItemStruct& item, const QString& fieldName);
    static bool setFieldValue(ItemStruct& item, const QString& fieldName, const QVariant& value);
};

template<typename ItemStruct>
class DapGenericModel : public DapGenericModelBase
{

public:
    using Item = ItemStruct;
    using Bridge = DapGenericBridge<ItemStruct>;
    
    enum class FieldId 
    {
        invalid = -1,
    };

public:
    explicit DapGenericModel(QObject* a_parent = nullptr);
    ~DapGenericModel() = default;

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Override virtual methods from base class for QML access
    void clear() override;
    bool isEmpty() const override;
    int size() const override;
    int count() const override;
    QVariantMap getObject(int index) const override;
    QVariant get(int index) override;
    QVariant get(int index) const override;

    bool updateModel(const QList<Item>& newItems);
    bool softUpdate(const QList<Item>& newItems);
    int add(const Item& item);
    void insert(int index, const Item& item);
    void insertAtBeginning(const Item& item);
    void insertAtEnd(const Item& item);
    void insertBefore(const Item& item, const Item& beforeItem);
    void insertAfter(const Item& item, const Item& afterItem);
    void remove(int index);
    void removeRange(int first, int last);
    void removeItems(const QList<int>& indices);
    void removeItemsByCondition(std::function<bool(const Item&)> condition);
    void removeItemsByField(const QString& fieldName, const QVariant& value);
    const Item& at(int index) const;
    Item value(int index) const;
    void set(int index, const Item& item);
    int indexOf(const Item& item) const;
    int fieldId(const QString& fieldName) const;
    
    const Item& getItem(int index) const;

    // Public access methods for external classes (SAFER APPROACH)
    const QList<Item>& getItems() const { return m_items; }
    QList<Item> getItemsCopy() const { return m_items; }
    void setItems(const QList<Item>& items);
    void modifyItem(int index, std::function<void(Item&)> modifier);
    void modifyItems(std::function<void(QList<Item>&)> modifier);
    
    // Batch operations for safe external modifications
    void addItems(const QList<Item>& items);
    void insertItems(int index, const QList<Item>& items);
    void replaceItems(int index, int count, const QList<Item>& newItems);
    void updateItems(const QList<std::pair<int, Item>>& updates);

    // Additional utility methods
    QList<int> findIndicesByField(const QString& fieldName, const QVariant& value) const;
    QList<int> findIndicesByCondition(std::function<bool(const Item&)> condition) const;
    bool containsItem(const Item& item) const;
    int countByField(const QString& fieldName, const QVariant& value) const;
    void sort(std::function<bool(const Item&, const Item&)> comparator);
    void sortByField(const QString& fieldName, bool ascending = true);
    void filter(std::function<bool(const Item&)> predicate);

    QVariant operator[](int index) { return get(index); }
    const QVariant operator[](int index) const { return get(index); }

protected:
    QList<Item> m_items;
    QHash<int, QByteArray> m_roleNames;

private:
    void setupRoleNames();
    
    template<size_t... I>
    void setupRoleNamesHelper(const auto& fields, std::index_sequence<I...>);
    
    QVariant getFieldValueByRole(const Item& item, int role) const;
    
    // Helper methods for runtime field access
    QString getFieldNameByIndex(const auto& fields, int index) const;
    
    template<size_t... I>
    QString getFieldNameByIndexHelper(const auto& fields, int index, std::index_sequence<I...>) const;
    
    // Helper method to extract fields to QVariantMap
    template<size_t... I>
    void extractFieldsToMap(const Item& item, const auto& fields, QVariantMap& result, std::index_sequence<I...>) const;
    void extractFieldsToMap(const Item& item, const auto& fields, QVariantMap& result) const;
};

#endif // DAPGENERICMODEL_H 
