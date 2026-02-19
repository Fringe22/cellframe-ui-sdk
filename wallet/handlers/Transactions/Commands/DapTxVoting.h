#ifndef DAPTXVOTING_H
#define DAPTXVOTING_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxVoting : public DapAbstractTransactionCommand
{
public:
    explicit DapTxVoting(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXVOTING_H
