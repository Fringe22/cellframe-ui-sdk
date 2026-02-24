#ifndef DAPTXVOTE_H
#define DAPTXVOTE_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxVote : public DapAbstractTransactionCommand
{
public:
    explicit DapTxVote(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXVOTE_H
