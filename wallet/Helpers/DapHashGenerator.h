#pragma once

#include <QString>

class DapHashGenerator
{
public:
    DapHashGenerator() = default;
    static QString getHash();
private:
    static QString getRandomString();
};
