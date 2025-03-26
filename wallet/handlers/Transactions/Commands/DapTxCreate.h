#ifndef DAPTXCREATE_H
#define DAPTXCREATE_H

#include <QObject>


#include "../base/DapAbstractTransactionCommand.h"

class DapTxCreate : public DapAbstractTransactionCommand
{
    Q_OBJECT
public:
    explicit DapTxCreate(const QString &asServiceName, QObject *parent = nullptr);

private:

    QByteArray preparationJson(const QVariant &data, const QVariant &change) override;
    QMap<QString, dap_chain_net_id_t> NET_LIST = {
                                                  {"riemann", {.uint64 = 0x000000000000dddd}},
                                                  {"raiden",  {.uint64 = 0x000000000000bbbb}},
                                                  {"KelVPN",  {.uint64 = 0x1807202300000000}},
                                                  {"Backbone",{.uint64 = 0x0404202200000000}},
                                                  {"mileena", {.uint64 = 0x000000000000cccc}},
                                                  {"subzero", {.uint64 = 0x000000000000acca}}};
};

#endif // DAPTXCREATE_H
