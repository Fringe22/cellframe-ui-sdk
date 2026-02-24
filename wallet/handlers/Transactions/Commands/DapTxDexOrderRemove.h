#ifndef DAPTXDEXORDERREMOVE_H
#define DAPTXDEXORDERREMOVE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxDexOrderRemove : public DapAbstractTransactionCommand
{
public:
    explicit DapTxDexOrderRemove(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXDEXORDERREMOVE_H
