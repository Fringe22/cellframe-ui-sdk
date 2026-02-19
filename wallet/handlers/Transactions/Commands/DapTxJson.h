#ifndef DAPTXJSON_H
#define DAPTXJSON_H

#include "../base/DapAbstractTransactionCommand.h"

class DapTxJson : public DapAbstractTransactionCommand
{
public:
    explicit DapTxJson(const std::string& name);

protected:
    std::string preparationJson(const DapJsonObject& data, std::string& errorMessage) override;
};

#endif // DAPTXJSON_H
