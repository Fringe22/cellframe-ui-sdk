#include "DapCoin.h"
#include <QDebug>

namespace Dap
{
    Coin::Coin()
    : m_value(uint256_0)
    {}

    Coin::Coin(const uint256_t& other)
        : m_value(other)
    {}

    Coin::Coin(const QString& str)
    {
        if(isValid(str))
        {
            m_value = dap_uint256_scan_decimal(str.toStdString().data());
        }
        else
        {
            qDebug() << "Value is not valid: " << str;
            m_value = uint256_0;
        }
    }

    Coin:: Coin(const Coin& other)
        : m_value(other.m_value)
    {}

    Coin Coin::operator=(const Coin& other)
    {
        if (this != &other)
        {
            m_value = other.m_value;
        }
        return *this;
    }

    Coin Coin::operator=(const QString& str)
    {
        m_value = dap_uint256_scan_decimal(str.toStdString().data());
        return *this;
    }

    Coin Coin::operator=(const double& dec_val)
    {
        if(dec_val < 0)
        {
            qDebug() << "Value is not valid: " << dec_val;
            m_value = uint256_0;
        }
        else
        {
            QString tmpVal = QString::number(dec_val);
            m_value = dap_uint256_scan_decimal(tmpVal.toStdString().data());
        }

        return *this;
    }

    Coin Coin::operator=(const int int_val)
    {
        if(int_val < 0)
        {
            qDebug() << "Value is not valid: " << int_val;
            m_value = uint256_0;
        }
        else
        {
            QString tmpVal = QString::number(int_val);
            tmpVal += ".0";
            m_value = dap_uint256_scan_decimal(tmpVal.toStdString().data());
        }

        return *this;
    }

    Coin Coin::operator+(const Coin& other) const
    {
        uint256_t result;
        SUM_256_256(m_value, other.m_value, &result);
        return std::move(result);
    }

    Coin Coin::operator-(const Coin& other) const
    {
        uint256_t result;
        if(*this < other)
        {
            qDebug() << "[Coin] There is no support for negative numbers, the result is zero.";
            return uint256_0;
        }
        SUBTRACT_256_256(m_value, other.m_value, &result);
        return std::move(result);
    }

    Coin Coin::operator*(const Coin& other) const
    {
        uint256_t result;
        MULT_256_COIN(m_value, other.m_value, &result);
        return std::move(result);
    }

    Coin Coin::operator /(const Coin& other) const
    {
        uint256_t result;
        DIV_256_COIN(m_value, other.m_value, &result);
        return std::move(result);
    }

    Coin Coin::operator *(const int int_val) const
    {
        uint256_t result;
        if(int_val < 0)
        {
            qDebug() << "Value is not valid: " << int_val;
            result = uint256_0;
        }
        else
        {
            QString tmpVal = QString::number(int_val);
            tmpVal += ".0";
            uint256_t tmpValUint =  dap_uint256_scan_decimal(tmpVal.toStdString().data());
            MULT_256_COIN(m_value, tmpValUint, &result);
        }
        return std::move(result);
    }

    Coin Coin::operator/(const int int_val) const
    {
        uint256_t result;
        if(int_val < 0)
        {
            qDebug() << "Value is not valid: " << int_val;
            result = uint256_0;
        }
        else
        {
            QString tmpVal = QString::number(int_val);
            tmpVal += ".0";
            uint256_t tmpValUint =  dap_uint256_scan_decimal(tmpVal.toStdString().data());
            DIV_256_COIN(m_value, tmpValUint, &result);
        }
        return std::move(result);
    }

    Coin Coin::operator+=(const Coin& other)
    {
        SUM_256_256(m_value, other.m_value, &m_value);
        return *this;
    }

    bool Coin::operator==(const Coin& other) const
    {
        return compare256(m_value, other.m_value) == 0;
    }

    bool Coin::operator!=(const Coin& other) const
    {
        return compare256(m_value, other.m_value) != 0;
    }

    bool Coin::operator>=(const Coin& other) const
    {
        return compare256(m_value, other.m_value) >= 0;
    }

    bool Coin::operator<=(const Coin& other) const
    {
        return compare256(m_value, other.m_value) <= 0;
    }

    bool Coin::operator>(const Coin& other) const
    {
        return compare256(m_value, other.m_value) > 0;
    }

    bool Coin::operator<(const Coin& other) const
    {
        return compare256(m_value, other.m_value) < 0;
    }

    QString Coin::toCoinsString() const
    {
        return dap_uint256_decimal_to_char(m_value);
    }

    QString Coin::toDatoshiString() const
    {
        return dap_uint256_uninteger_to_char(m_value);
    }

    bool Coin::isValid(const QString& str) const
    {
        if(str.size() > 72)
        {
            return false;
        }
        return str.contains(REGULAR_VALID_VALUE);
    }

    std::ostream& operator<<(std::ostream& os, const Coin& v)
    {
        os << v.toCoinsString() << " " << v.toDatoshiString();
        return os;
    }

    void Coin::fromDatoshi(const QString& datoshi)
    {
        if(datoshi.isEmpty())
        {
            qWarning() << "[Coin] datoshi is empty";
            return;
        }
        if(!datoshi.contains(REGULAR_VALID_DATOSHI_VALUE))
        {
            qWarning() << "[Coin] Value is not valid. datoshi: " << datoshi;
            return;
        }
        m_value = dap_uint256_scan_uninteger(datoshi.toStdString().data());
    }
}
