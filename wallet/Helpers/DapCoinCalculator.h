#pragma once

#include <QObject>
#include <QString>
#include "../../cpp-cellframe/DapTypes/DapCoin.h"

class DapCoinCalculator : public QObject
{
    Q_OBJECT

public:
    explicit DapCoinCalculator(QObject *parent = nullptr);

    // Basic arithmetic operations with string inputs/outputs
    Q_INVOKABLE QString add(const QString& value1, const QString& value2);
    Q_INVOKABLE QString subtract(const QString& value1, const QString& value2);
    Q_INVOKABLE QString multiply(const QString& value, const QString& multiplier);
    Q_INVOKABLE QString divide(const QString& value, const QString& divisor);
    
    // Comparison operations
    Q_INVOKABLE bool isGreater(const QString& value1, const QString& value2);
    Q_INVOKABLE bool isLess(const QString& value1, const QString& value2);
    Q_INVOKABLE bool isEqual(const QString& value1, const QString& value2);
    Q_INVOKABLE bool isGreaterOrEqual(const QString& value1, const QString& value2);
    Q_INVOKABLE bool isLessOrEqual(const QString& value1, const QString& value2);
    
    // Utility functions
    Q_INVOKABLE QString max(const QString& value1, const QString& value2);
    Q_INVOKABLE QString min(const QString& value1, const QString& value2);
    Q_INVOKABLE bool isValid(const QString& value);
    Q_INVOKABLE QString roundToPrecision(const QString& value, int decimalPlaces);
    
    // Convert between different formats
    Q_INVOKABLE QString toDatoshi(const QString& coinValue);
    Q_INVOKABLE QString fromDatoshi(const QString& datoshiValue);
}; 