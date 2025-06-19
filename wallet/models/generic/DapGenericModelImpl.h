#include "DapGenericModelBase.h"
#include "DapGenericModel.h"

template<typename ItemStruct>
DapGenericBridge<ItemStruct>::DapGenericBridge(Data* a_data) : d(a_data)
{
    if (d) d->bridge = this;
}

template<typename ItemStruct>
DapGenericBridge<ItemStruct>::DapGenericBridge(QObject* a_parent) 
    : DapGenericBridgeBase(a_parent), d(new Data())
{
    d->bridge = this;
}

template<typename ItemStruct>
DapGenericBridge<ItemStruct>::DapGenericBridge(const DapGenericBridge& a_src) 
    : DapGenericBridgeBase(a_src.parent()), d(new Data(*a_src.d))
{
    d->bridge = this;
}

template<typename ItemStruct>
DapGenericBridge<ItemStruct>::DapGenericBridge(DapGenericBridge&& a_src) 
    : DapGenericBridgeBase(a_src.parent()), d(a_src.d)
{
    a_src.d = nullptr;
    if (d) d->bridge = this;
}

template<typename ItemStruct>
DapGenericBridge<ItemStruct>::~DapGenericBridge()
{
    delete d;
}

template<typename ItemStruct>
QVariant DapGenericBridge<ItemStruct>::getValue(const QString& fieldName) const
{
    if (!d) return QVariant();
    return getFieldValue(d->item, fieldName);
}

template<typename ItemStruct>
void DapGenericBridge<ItemStruct>::setValue(const QString& fieldName, const QVariant& value)
{
    if (!d) return;
    if (setFieldValue(d->item, fieldName, value))
    {
        // Emit appropriate signal (would need signal mapping)
        emit valueChanged(fieldName);
    }
}

template<typename ItemStruct>
QVariant DapGenericBridge<ItemStruct>::operator[](const QString& fieldName) const
{
    return getValue(fieldName);
}

template<typename ItemStruct>
DapGenericBridge<ItemStruct>& DapGenericBridge<ItemStruct>::operator=(const DapGenericBridge& a_src)
{
    if (this != &a_src)
    {
        if (d) delete d;
        d = new Data(*a_src.d);
        d->bridge = this;
    }
    return *this;
}

template<typename ItemStruct>
DapGenericBridge<ItemStruct>& DapGenericBridge<ItemStruct>::operator=(DapGenericBridge&& a_src)
{
    if (this != &a_src)
    {
        if (d) delete d;
        d = a_src.d;
        a_src.d = nullptr;
        if (d) d->bridge = this;
    }
    return *this;
}

// DapGenericModel implementation

template<typename ItemStruct>
DapGenericModel<ItemStruct>::DapGenericModel(QObject* a_parent)
    : DapGenericModelBase(a_parent)
{
    setupRoleNames();
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent)
    return m_items.size();
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent)
    return FieldExtractor<ItemStruct>::getFieldCount();
}

template<typename ItemStruct>
QVariant DapGenericModel<ItemStruct>::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_items.size())
        return QVariant();

    const Item& item = m_items.at(index.row());
    return getFieldValueByRole(item, role);
}

template<typename ItemStruct>
QHash<int, QByteArray> DapGenericModel<ItemStruct>::roleNames() const
{
    return m_roleNames;
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::clear()
{
    beginResetModel();
    m_items.clear();
    endResetModel();
    emit sizeChanged();
}

template<typename ItemStruct>
bool DapGenericModel<ItemStruct>::updateModel(const QList<Item>& newItems)
{
    beginResetModel();
    m_items = newItems;
    endResetModel();
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
    return true;
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::add(const Item& item)
{
    int index = m_items.size();
    beginInsertRows(QModelIndex(), index, index);
    m_items.append(item);
    endInsertRows();
    emit sizeChanged();
    return index;
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::insert(int index, const Item& item)
{
    if (index < 0 || index > m_items.size())
        return;
        
    beginInsertRows(QModelIndex(), index, index);
    m_items.insert(index, item);
    endInsertRows();
    emit sizeChanged();
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::remove(int index)
{
    if (index < 0 || index >= m_items.size())
        return;
        
    beginRemoveRows(QModelIndex(), index, index);
    m_items.removeAt(index);
    endRemoveRows();
    emit sizeChanged();
}

template<typename ItemStruct>
const typename DapGenericModel<ItemStruct>::Item& DapGenericModel<ItemStruct>::at(int index) const
{
    return m_items.at(index);
}

template<typename ItemStruct>
typename DapGenericModel<ItemStruct>::Item DapGenericModel<ItemStruct>::value(int index) const
{
    if (index < 0 || index >= m_items.size())
        return Item{};
    return m_items.at(index);
}

template<typename ItemStruct>
QVariant DapGenericModel<ItemStruct>::get(int index)
{
    if (index < 0 || index >= m_items.size())
        return QVariant();

    Bridge* bridge = new Bridge();
    bridge->d->item = m_items.at(index);
    return QVariant::fromValue(bridge);
}

template<typename ItemStruct>
const QVariant DapGenericModel<ItemStruct>::get(int index) const
{
    if (index < 0 || index >= m_items.size())
        return QVariant();

    Bridge* bridge = new Bridge();
    bridge->d->item = m_items.at(index);
    return QVariant::fromValue(bridge);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::set(int index, const Item& item)
{
    if (index < 0 || index >= m_items.size())
        return;
        
    m_items[index] = item;
    QModelIndex modelIndex = this->index(index, 0);
    emit dataChanged(modelIndex, modelIndex);
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::indexOf(const Item& item) const
{
    return m_items.indexOf(item);
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::fieldId(const QString& fieldName) const
{
    auto fields = FieldExtractor<ItemStruct>::getFields();
    return getFieldIdHelper(fields, fieldName, 
                           std::make_index_sequence<std::tuple_size_v<std::remove_reference_t<std::remove_const_t<decltype(fields)>>>>{});
}

template<typename ItemStruct>
const typename DapGenericModel<ItemStruct>::Item& DapGenericModel<ItemStruct>::getItem(int index) const
{
    if (index < 0 || index >= m_items.size())
    {
        static Item emptyItem;
        return emptyItem;
    }
    return m_items.at(index);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::setupRoleNames()
{
    auto fields = FieldExtractor<ItemStruct>::getFields();
    setupRoleNamesHelper(fields, std::make_index_sequence<std::tuple_size_v<std::remove_reference_t<std::remove_const_t<decltype(fields)>>>>{});
}

template<typename ItemStruct>
template<size_t... I>
void DapGenericModel<ItemStruct>::setupRoleNamesHelper(const auto& fields, std::index_sequence<I...>)
{
    m_roleNames.clear();
    m_roleNames[Qt::DisplayRole] = "display";
    
    ((m_roleNames[Qt::UserRole + I] = QString(std::get<I>(fields).first).toUtf8()), ...);
}

template<typename ItemStruct>
QVariant DapGenericModel<ItemStruct>::getFieldValueByRole(const Item& item, int role) const
{
    if (role == Qt::DisplayRole)
    {
        // Return first field as display role
        auto fields = FieldExtractor<ItemStruct>::getFields();
        if constexpr (std::tuple_size_v<std::remove_reference_t<std::remove_const_t<decltype(fields)>>> > 0)
        {
            return item.getFieldValue(std::get<0>(fields).first);
        }
        return QVariant();
    }
    
    if (role >= Qt::UserRole)
    {
        auto fields = FieldExtractor<ItemStruct>::getFields();
        int fieldIndex = role - Qt::UserRole;
        if (fieldIndex >= 0 && fieldIndex < static_cast<int>(std::tuple_size_v<std::remove_reference_t<std::remove_const_t<decltype(fields)>>>))
        {
            // Use a helper function to get field name by index
            return item.getFieldValue(getFieldNameByIndex(fields, fieldIndex));
        }
    }
    
    return QVariant();
}

// Helper function to get field name by index at runtime
template<typename ItemStruct>
QString DapGenericModel<ItemStruct>::getFieldNameByIndex(const auto& fields, int index) const
{
    return getFieldNameByIndexHelper(fields, index, 
                                    std::make_index_sequence<std::tuple_size_v<std::remove_reference_t<std::remove_const_t<decltype(fields)>>>>{});
}

template<typename ItemStruct>
template<size_t... I>
QString DapGenericModel<ItemStruct>::getFieldNameByIndexHelper(const auto& fields, int index, std::index_sequence<I...>) const
{
    QString result;
    ((I == static_cast<size_t>(index) ? (result = std::get<I>(fields).first, true) : false) || ...);
    return result;
}

// Template specialization for Bridge methods - generic implementation
template<typename ItemStruct>
QVariant DapGenericBridge<ItemStruct>::getFieldValue(const ItemStruct& item, const QString& fieldName)
{
    return item.getFieldValue(fieldName);
}

template<typename ItemStruct>
bool DapGenericBridge<ItemStruct>::setFieldValue(ItemStruct& item, const QString& fieldName, const QVariant& value)
{
    return item.setFieldValue(fieldName, value);
} 