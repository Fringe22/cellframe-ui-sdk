# DapHistoryManager

Оптимизированный менеджер для управления историей транзакций с поддержкой пагинации и дедупликации.

## Особенности

- **Высокая производительность**: O(1) поиск и дедупликация транзакций
- **Пагинация**: Загрузка данных по кускам
- **Кэширование**: Интеллектуальное кэширование с автоматической очисткой
- **Многопоточность**: Thread-safe операции с очередью запросов
- **Автообновление**: Автоматическое обновление активных кошельков
- **Статистика**: Подробная статистика по кошелькам

## Основные компоненты

### HistoryItem
Структура данных для хранения информации о транзакции с оптимизированной сортировкой.

### NetworkHistoryData
Оптимизированная структура данных для каждой сети:
- Hash-based хранение для быстрого поиска
- Упорядоченный список для отображения
- Метаданные для пагинации

### WalletHistoryData
Данные кошелька с информацией о всех сетях и текущем состоянии.

## API

### Основные методы

```cpp
// Загрузка данных по кускам
void loadHistoryChunk(const QString& walletName, 
                      const QString& networkName, 
                      int offset = 0, 
                      int limit = 50);

// Проверка доступности дополнительных данных
bool hasMoreData(const QString& walletName, 
                 const QString& networkName) const;

// Получение количества загруженных элементов
int getTotalLoadedCount(const QString& walletName, 
                        const QString& networkName) const;

// Получение истории для сети
QVariantList getHistoryForNetwork(const QString& walletName, 
                                  const QString& networkName, 
                                  int maxItems = -1) const;

// Получение последних транзакций
QVariantList getRecentHistory(const QString& walletName, 
                              int maxItems = 20) const;

// Обновление истории
void refreshHistory(const QString& walletName, 
                    const QString& networkName = QString());

// Очистка кэша
void clearHistoryCache(const QString& walletName = QString());

// Статистика
QVariantMap getHistoryStats(const QString& walletName) const;
```

### Сигналы

```cpp
// Данные загружены
void historyDataLoaded(const QString& walletName, 
                       const QString& networkName, 
                       int newItemsCount);

// Начало/конец загрузки
void historyLoadingStarted(const QString& walletName, 
                           const QString& networkName);
void historyLoadingFinished(const QString& walletName, 
                            const QString& networkName, 
                            bool success);

// Новая транзакция обнаружена
void newTransactionDetected(const QString& walletName, 
                            const QString& networkName, 
                            const QString& txHash);

// Изменение статистики
void historyStatsChanged(const QString& walletName);
```

## Конфигурация

```cpp
// Размер порции по умолчанию
void setDefaultChunkSize(int size);

// Максимальное количество элементов в кэше
void setMaxCachedItems(int maxItems);

// Интервал автообновления (в секундах)
void setAutoRefreshInterval(int seconds);
```

## Пример использования

### C++
```cpp
auto* historyManager = new DapHistoryManager(dataManager);

// Подписка на сигналы
connect(historyManager, &DapHistoryManager::historyDataLoaded,
        [](const QString& wallet, const QString& network, int count) {
            qDebug() << "Loaded" << count << "items for" << wallet << network;
        });

// Загрузка первой порции
historyManager->loadHistoryChunk("MyWallet", "Backbone", 0, 50);

// Загрузка следующей порции
if (historyManager->hasMoreData("MyWallet", "Backbone")) {
    int currentCount = historyManager->getTotalLoadedCount("MyWallet", "Backbone");
    historyManager->loadHistoryChunk("MyWallet", "Backbone", currentCount, 50);
}

// Получение данных
QVariantList recentHistory = historyManager->getRecentHistory("MyWallet", 20);
QVariantMap stats = historyManager->getHistoryStats("MyWallet");
```

### QML
```qml
// Подключение к QML контексту
historyManager.loadHistoryChunk("MyWallet", "Backbone", 0, 50)

// Проверка доступности данных
if (historyManager.hasMoreData("MyWallet", "Backbone")) {
    // Загрузить еще
}

// Получение статистики
var stats = historyManager.getHistoryStats("MyWallet")
console.log("Total transactions:", stats.totalTransactions)
```

## Алгоритм дедупликации

1. **Быстрая проверка**: `QSet<QString>` для O(1) проверки существования по `tx_hash`
2. **Инкрементальное обновление**: Добавление только новых транзакций
3. **Автоматическая сортировка**: По времени (новые сначала)
4. **Ограничение памяти**: Автоматическое удаление старых данных

## Производительность

| Операция | Сложность | Описание |
|----------|-----------|----------|
| Поиск дубликатов | O(n) | Один проход по новым данным |
| Проверка существования | O(1) | Hash-table lookup |
| Добавление элемента | O(1) | Вставка в hash-table |
| Сортировка | O(log n) | Только для новых элементов |

## Интеграция

Для интеграции с существующим кодом необходимо:

1. Добавить `DapHistoryManager` в `DapDataManager`
2. Настроить получение адресов кошельков
3. Подключить команды для запросов истории
4. Настроить QML контекст при необходимости

## Миграция

Менеджер полностью совместим с существующими структурами данных и может использоваться параллельно с текущей реализацией для постепенной миграции. 