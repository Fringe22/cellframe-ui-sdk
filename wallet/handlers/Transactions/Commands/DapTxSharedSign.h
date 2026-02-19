#ifndef DAPTXSHAREDSIGN_H
#define DAPTXSHAREDSIGN_H

#pragma once

#include "../base/DapAbstractTransactionCommand.h"

class DapTxSharedSign : public DapAbstractTransactionCommand
{
public:
    explicit DapTxSharedSign(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXSHAREDSIGN_H