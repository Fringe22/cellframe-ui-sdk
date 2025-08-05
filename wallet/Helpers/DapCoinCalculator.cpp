#include "DapCoinCalculator.h"

DapCoinCalculator::DapCoinCalculator(QObject *parent) : QObject(parent)
{
}

QString DapCoinCalculator::add(const QString &value1, const QString &value2)
{
    Dap::Coin result = Dap::Coin(value1) + Dap::Coin(value2);
    return result.toCoinsString();
}

QString DapCoinCalculator::subtract(const QString &value1, const QString &value2)
{
    Dap::Coin result = Dap::Coin(value1) - Dap::Coin(value2);
    return result.toCoinsString();
}

QString DapCoinCalculator::multiply(const QString &value, const QString &multiplier)
{
    Dap::Coin result = Dap::Coin(value) * Dap::Coin(multiplier);
    return result.toCoinsString();
}

QString DapCoinCalculator::divide(const QString &value, const QString &divisor)
{
    Dap::Coin result = Dap::Coin(value) / Dap::Coin(divisor);
    return result.toCoinsString();
}

bool DapCoinCalculator::isGreater(const QString &value1, const QString &value2)
{
    return Dap::Coin(value1) > Dap::Coin(value2);
}

bool DapCoinCalculator::isLess(const QString &value1, const QString &value2)
{
    return Dap::Coin(value1) < Dap::Coin(value2);
}

bool DapCoinCalculator::isEqual(const QString &value1, const QString &value2)
{
    return Dap::Coin(value1) == Dap::Coin(value2);
}

bool DapCoinCalculator::isGreaterOrEqual(const QString &value1, const QString &value2)
{
    return Dap::Coin(value1) >= Dap::Coin(value2);
}

bool DapCoinCalculator::isLessOrEqual(const QString &value1, const QString &value2)
{
    return Dap::Coin(value1) <= Dap::Coin(value2);
}

QString DapCoinCalculator::max(const QString &value1, const QString &value2)
{
    Dap::Coin coin1(value1);
    Dap::Coin coin2(value2);
    return (coin1 >= coin2) ? coin1.toCoinsString() : coin2.toCoinsString();
}

QString DapCoinCalculator::min(const QString &value1, const QString &value2)
{
    Dap::Coin coin1(value1);
    Dap::Coin coin2(value2);
    return (coin1 <= coin2) ? coin1.toCoinsString() : coin2.toCoinsString();
}

bool DapCoinCalculator::isValid(const QString &value)
{
    Dap::Coin coin(value);

    if (value.contains('.'))
    {
        QString result = coin.toCoinsString();
        if (result != value.trimmed())
            return false;
    }
    else if (value.contains('e'))
    {
        QString result = coin.toCoinsString();
        if (result == "0.0")
            return false;
    }
    else
    {
        QString result = coin.toDatoshiString();
        if (result != value.trimmed())
            return false;
    }

    return true;
}

QString DapCoinCalculator::roundToPrecision(const QString &value, int decimalPlaces)
{
    Dap::Coin coin(value);
    // Get the string representation and manually round to specified decimal places
    QString coinStr = coin.toCoinsString();

    // Find decimal point
    int decimalIndex = coinStr.indexOf('.');
    if (decimalIndex == -1)
    {
        // No decimal point, add if needed
        if (decimalPlaces > 0)
        {
            coinStr += ".";
            for (int i = 0; i < decimalPlaces; ++i)
            {
                coinStr += "0";
            }
        }
        return Dap::Coin(coinStr).toCoinsString();
    }
    else
    {
        // Truncate or pad to specified decimal places
        int currentDecimals = coinStr.length() - decimalIndex - 1;
        if (currentDecimals > decimalPlaces)
        {
            // Truncate
            coinStr = coinStr.left(decimalIndex + decimalPlaces + 1);
        }
        else if (currentDecimals < decimalPlaces)
        {
            // Pad with zeros
            for (int i = currentDecimals; i < decimalPlaces; ++i)
            {
                coinStr += "0";
            }
        }
        return Dap::Coin(coinStr).toCoinsString();
    }
}

QString DapCoinCalculator::toDatoshi(const QString &coinValue)
{
    Dap::Coin coin(coinValue);
    return coin.toDatoshiString();
}

QString DapCoinCalculator::fromDatoshi(const QString &datoshiValue)
{
    Dap::Coin coin;
    coin.fromDatoshi(datoshiValue);
    return coin.toCoinsString();
}
