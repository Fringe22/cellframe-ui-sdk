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
bool DapGenericModel<ItemStruct>::isEmpty() const
{
    return m_items.isEmpty();
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::size() const
{
    return m_items.size();
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::count() const
{
    return m_items.size();
}

template<typename ItemStruct>
bool DapGenericModel<ItemStruct>::updateModel(const QList<Item>& newItems)
{
    // Fast path: empty newItems -> clear
    if (newItems.isEmpty())
    {
        if (!m_items.isEmpty())
            clear();
        return true;
    }
    
    // Fast path: empty model -> bulk insert
    if (m_items.isEmpty())
    {
        beginInsertRows(QModelIndex(), 0, newItems.size() - 1);
        m_items = newItems;
        endInsertRows();
        emit sizeChanged();
        emit sigSizeChanged(m_items.size());
        return true;
    }
    
    // Remove items not in newItems (from end)
    for (int i = m_items.size() - 1; i >= 0; --i)
    {
        if (!newItems.contains(m_items.at(i)))
            remove(i);
    }
    
    // Update/add/reorder - O(n) amortized with indexOf using hash comparison
    for (int targetIdx = 0; targetIdx < newItems.size(); ++targetIdx)
    {
        const Item& newItem = newItems.at(targetIdx);
        int currentIdx = m_items.indexOf(newItem);
        
        if (currentIdx < 0)
        {
            insert(targetIdx, newItem);
        }
        else
        {
            set(currentIdx, newItem);
            if (currentIdx != targetIdx)
            {
                Item moving = m_items.at(currentIdx);
                remove(currentIdx);
                insert(targetIdx, moving);
            }
        }
    }

    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
    return true;
}

template<typename ItemStruct>
bool DapGenericModel<ItemStruct>::softUpdate(const QList<Item>& newItems)
{
    // Same items, possibly different order -> use layoutChanged (no flicker)
    if (m_items.size() == newItems.size() && !m_items.isEmpty())
    {
        emit layoutAboutToBeChanged();
        m_items = newItems;
        emit layoutChanged();
        return true;
    }
    
    // Different size -> reset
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
void DapGenericModel<ItemStruct>::insertAtBeginning(const Item& item)
{
    insert(0, item);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::insertAtEnd(const Item& item)
{
    insert(m_items.size(), item);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::insertBefore(const Item& item, const Item& beforeItem)
{
    int index = indexOf(beforeItem);
    if (index >= 0)
    {
        insert(index, item);
    }
    else
    {
        // If beforeItem not found, insert at the end
        insertAtEnd(item);
    }
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::insertAfter(const Item& item, const Item& afterItem)
{
    int index = indexOf(afterItem);
    if (index >= 0)
    {
        insert(index + 1, item);
    }
    else
    {
        // If afterItem not found, insert at the end
        insertAtEnd(item);
    }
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
void DapGenericModel<ItemStruct>::removeRange(int first, int last)
{
    if (first < 0 || last >= m_items.size() || first > last)
        return;
        
    int count = last - first + 1;
    beginRemoveRows(QModelIndex(), first, last);
    
    // Remove items in reverse order to maintain indices
    for (int i = last; i >= first; --i)
    {
        m_items.removeAt(i);
    }
    
    endRemoveRows();
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::removeItems(const QList<int>& indices)
{
    if (indices.isEmpty())
        return;
        
    // Sort indices in descending order to remove from end to beginning
    QList<int> sortedIndices = indices;
    std::sort(sortedIndices.begin(), sortedIndices.end(), std::greater<int>());
    
    // Remove duplicates
    sortedIndices.erase(std::unique(sortedIndices.begin(), sortedIndices.end()), sortedIndices.end());
    
    // Validate indices
    for (int index : sortedIndices)
    {
        if (index < 0 || index >= m_items.size())
            return;
    }
    
    // Use reset model for multiple removals to avoid complex index management
    beginResetModel();
    
    for (int index : sortedIndices)
    {
        m_items.removeAt(index);
    }
    
    endResetModel();
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::removeItemsByCondition(std::function<bool(const Item&)> condition)
{
    if (!condition)
        return;
        
    QList<int> indicesToRemove;
    
    // Find indices of items that match the condition
    for (int i = 0; i < m_items.size(); ++i)
    {
        if (condition(m_items.at(i)))
        {
            indicesToRemove.append(i);
        }
    }
    
    // Remove items using the existing method
    removeItems(indicesToRemove);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::removeItemsByField(const QString& fieldName, const QVariant& value)
{
    auto condition = [fieldName, value](const Item& item) -> bool
    {
        return item.getFieldValue(fieldName) == value;
    };
    
    removeItemsByCondition(condition);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::setItems(const QList<Item>& items)
{
    beginResetModel();
    m_items = items;
    endResetModel();
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::modifyItem(int index, std::function<void(Item&)> modifier)
{
    if (index < 0 || index >= m_items.size() || !modifier)
        return;
        
    modifier(m_items[index]);
    
    QModelIndex modelIndex = this->index(index, 0);
    emit dataChanged(modelIndex, modelIndex);
    emit sigItemChanged(index);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::modifyItems(std::function<void(QList<Item>&)> modifier)
{
    if (!modifier)
        return;
        
    beginResetModel();
    modifier(m_items);
    endResetModel();
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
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
        
    const Item& item = m_items.at(index);
    return QVariant::fromValue(item);
}

template<typename ItemStruct>
QVariant DapGenericModel<ItemStruct>::get(int index) const
{
    if (index < 0 || index >= m_items.size())
        return QVariant();
        
    const Item& item = m_items.at(index);
    return QVariant::fromValue(item);
}

template<typename ItemStruct>
QVariantMap DapGenericModel<ItemStruct>::getObject(int index) const
{
    if (index < 0 || index >= m_items.size())
        return QVariantMap();
        
    const Item& item = m_items.at(index);
    QVariantMap result;
    
    // Extract fields to QVariantMap using the item's field metadata
    extractFieldsToMap(item, item.fields(), result);
    
    return result;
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

template<typename ItemStruct>
template<size_t... I>
void DapGenericModel<ItemStruct>::extractFieldsToMap(const Item& item, const auto& fields, QVariantMap& result, std::index_sequence<I...>) const
{
    // Extract each field using the field extraction system
    ((result[QString(std::get<I>(fields).first)] = item.getFieldValue(std::get<I>(fields).first)), ...);
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::extractFieldsToMap(const Item& item, const auto& fields, QVariantMap& result) const
{
    extractFieldsToMap(item, fields, result, 
                      std::make_index_sequence<std::tuple_size_v<std::remove_reference_t<std::remove_const_t<decltype(fields)>>>>{});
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

template<typename ItemStruct>
QList<int> DapGenericModel<ItemStruct>::findIndicesByField(const QString& fieldName, const QVariant& value) const
{
    QList<int> indices;
    
    for (int i = 0; i < m_items.size(); ++i)
    {
        if (m_items.at(i).getFieldValue(fieldName) == value)
        {
            indices.append(i);
        }
    }
    
    return indices;
}

template<typename ItemStruct>
QList<int> DapGenericModel<ItemStruct>::findIndicesByCondition(std::function<bool(const Item&)> condition) const
{
    QList<int> indices;
    
    if (!condition)
        return indices;
        
    for (int i = 0; i < m_items.size(); ++i)
    {
        if (condition(m_items.at(i)))
        {
            indices.append(i);
        }
    }
    
    return indices;
}

template<typename ItemStruct>
bool DapGenericModel<ItemStruct>::containsItem(const Item& item) const
{
    return m_items.contains(item);
}

template<typename ItemStruct>
int DapGenericModel<ItemStruct>::countByField(const QString& fieldName, const QVariant& value) const
{
    int count = 0;
    
    for (const auto& item : m_items)
    {
        if (item.getFieldValue(fieldName) == value)
        {
            ++count;
        }
    }
    
    return count;
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::sort(std::function<bool(const Item&, const Item&)> comparator)
{
    if (!comparator)
        return;
        
    beginResetModel();
    std::sort(m_items.begin(), m_items.end(), comparator);
    endResetModel();
    emit dataChanged(index(0, 0), index(m_items.size() - 1, 0));
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::sortByField(const QString& fieldName, bool ascending)
{
    if (m_items.isEmpty())
        return;
        
    beginResetModel();
    
    std::sort(m_items.begin(), m_items.end(), 
        [fieldName, ascending](const Item& a, const Item& b) {
            QVariant valueA = DapGenericBridge<ItemStruct>::getFieldValue(a, fieldName);
            QVariant valueB = DapGenericBridge<ItemStruct>::getFieldValue(b, fieldName);
            
            // Handle string comparison (case-insensitive for names)
            if (valueA.typeId() == QMetaType::QString && valueB.typeId() == QMetaType::QString)
            {
                QString strA = valueA.toString().toLower();
                QString strB = valueB.toString().toLower();
                return ascending ? (strA < strB) : (strB < strA);
            }
            
            // Handle numeric types
            if (valueA.canConvert<double>() && valueB.canConvert<double>())
            {
                double numA = valueA.toDouble();
                double numB = valueB.toDouble();
                return ascending ? (numA < numB) : (numB < numA);
            }
            
            // Handle integer types
            if (valueA.canConvert<qint64>() && valueB.canConvert<qint64>())
            {
                qint64 intA = valueA.toLongLong();
                qint64 intB = valueB.toLongLong();
                return ascending ? (intA < intB) : (intB < intA);
            }
            
            // Handle boolean types
            if (valueA.canConvert<bool>() && valueB.canConvert<bool>())
            {
                bool boolA = valueA.toBool();
                bool boolB = valueB.toBool();
                return ascending ? (boolA < boolB) : (boolB < boolA);
            }
            
            // Default: convert to string and compare
            QString strA = valueA.toString().toLower();
            QString strB = valueB.toString().toLower();
            return ascending ? (strA < strB) : (strB < strA);
        });
    
    endResetModel();
    emit dataChanged(index(0, 0), index(m_items.size() - 1, 0));
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::filter(std::function<bool(const Item&)> predicate)
{
    if (!predicate)
        return;
        
    beginResetModel();
    
    QList<Item> filteredItems;
    for (const auto& item : m_items)
    {
        if (predicate(item))
        {
            filteredItems.append(item);
        }
    }
    
    m_items = filteredItems;
    endResetModel();
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::addItems(const QList<Item>& items)
{
    if (items.isEmpty())
        return;
        
    int startIndex = m_items.size();
    int endIndex = startIndex + items.size() - 1;
    
    beginInsertRows(QModelIndex(), startIndex, endIndex);
    m_items.append(items);
    endInsertRows();
    
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
    
    // Emit individual item added signals
    for (int i = startIndex; i <= endIndex; ++i)
    {
        emit sigItemAdded(i);
    }
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::insertItems(int index, const QList<Item>& items)
{
    if (items.isEmpty() || index < 0 || index > m_items.size())
        return;
        
    int endIndex = index + items.size() - 1;
    
    beginInsertRows(QModelIndex(), index, endIndex);
    
    // Insert items in reverse order to maintain indices
    for (int i = items.size() - 1; i >= 0; --i)
    {
        m_items.insert(index, items.at(i));
    }
    
    endInsertRows();
    
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
    
    // Emit individual item added signals
    for (int i = index; i <= endIndex; ++i)
    {
        emit sigItemAdded(i);
    }
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::replaceItems(int index, int count, const QList<Item>& newItems)
{
    if (index < 0 || count < 0 || index + count > m_items.size())
        return;
        
    // Remove old items
    if (count > 0)
    {
        beginRemoveRows(QModelIndex(), index, index + count - 1);
        for (int i = 0; i < count; ++i)
        {
            m_items.removeAt(index);
        }
        endRemoveRows();
    }
    
    // Insert new items
    if (!newItems.isEmpty())
    {
        int endIndex = index + newItems.size() - 1;
        beginInsertRows(QModelIndex(), index, endIndex);
        
        for (int i = newItems.size() - 1; i >= 0; --i)
        {
            m_items.insert(index, newItems.at(i));
        }
        
        endInsertRows();
    }
    
    emit sizeChanged();
    emit sigSizeChanged(m_items.size());
}

template<typename ItemStruct>
void DapGenericModel<ItemStruct>::updateItems(const QList<std::pair<int, Item>>& updates)
{
    if (updates.isEmpty())
        return;
        
    // Validate all indices first
    for (const auto& update : updates)
    {
        if (update.first < 0 || update.first >= m_items.size())
            return;
    }
    
    // Apply updates
    for (const auto& update : updates)
    {
        int index = update.first;
        const Item& newItem = update.second;
        
        m_items[index] = newItem;
        
        QModelIndex modelIndex = this->index(index, 0);
        emit dataChanged(modelIndex, modelIndex);
        emit sigItemChanged(index);
    }
} 
