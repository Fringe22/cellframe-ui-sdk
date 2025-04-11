#ifndef DAPABSTRACTTRANSACTIONCOMMAND_H
#define DAPABSTRACTTRANSACTIONCOMMAND_H

#include <QObject>
#include <QVariantMap>


#include "handlers/DapCommandList.h"
#include "DapCoin.h"
#include "SDKInterface/DapWalletInterface.h"
#include "dap_chain_net_tx.h"
#include "handlers/Transactions/DapTransactionBaseCommand.h"

class DapAbstractTransactionCommand : public DapTransactionBaseCommand
{
    Q_OBJECT
public:

    explicit DapAbstractTransactionCommand(const QString &asServiceName, QObject *parent = nullptr);
    ~DapAbstractTransactionCommand();

   QVariant respondToClient(const QVariant &args = QVariant()) override;

    int getTypeTx();
    void setTypeTx(int type);

    virtual QByteArray preparationJson(const QVariant& data,  QString& errorMessage) = 0;
    virtual QByteArray createTx(const QVariant& data);

    QByteArray signTx(const QByteArray& txJson, const QString &walletName, const QString &walletPath);
    QByteArray calculateChange(const QVariant& data, const QString& nodeUrl); //outputs proc
    QByteArray sendTx(const QByteArray& json, const QString& nodeUrl);

    bool checkStandartData(const QVariant& data);

protected:
    QStringList getUrl(const QString& sourceUrl);
    void getChar(const QString &str, const char* strChar);
    QString getJsonErrors(const QByteArray& json);
private:
    QByteArray walletOutputsProcessing(QByteArray resultOutputs, QString amount, QString token, bool isNative = true);

protected:
    QMap<QString, dap_chain_net_id_t> NET_LIST = {
                                                  {"riemann", {.uint64 = 0x000000000000dddd}},
                                                  {"raiden", {.uint64 = 0x000000000000bbbb}},
                                                  {"KelVPN", {.uint64 = 0x1807202300000000}},
                                                  {"Backbone", {.uint64 = 0x0404202200000000}},
                                                  {"mileena", {.uint64 = 0x000000000000cccc}},
                                                  {"subzero", {.uint64 = 0x000000000000acca}}};
    //   network       chain     id
    QMap<QString, QMap<QString, QString>> CHAIN_LIST = {
        {"Backbone", {{"main", "0x0000000000000002"}
                     ,{"zerochain", "0x0000000000000000"}
                     }
        },
        {"KelVPN", {{"main", "0x0000000000000001"}
                   ,{"zerochain", "0x0000000000000000"}
                   }
        },
        {"raiden", {{"main", "0x0000000000000001"}
                   ,{"zerochain", "0x0000000000000000"}
                   }
        },
        {"riemann", {{"main", "0x0000000000000001"}
                    ,{"zerochain", "0x0000000000000000"}
                    }
        },
        {"mileena", {{"main", "0x0000000000000001"}
                     ,{"zerochain", "0x0000000000000000"}
                    }
        },
        {"subzero", {{"main", "0x0000000000000001"}
                    ,{"zerochain", "0x0000000000000000"}
                    }
        }
        };

private:
    int p_typeTx{-1};
};

#endif // DAPABSTRACTTRANSACTIONCOMMAND_H
