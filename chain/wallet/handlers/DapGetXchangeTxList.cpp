#include "DapGetXchangeTxList.h"

DapGetXchangeTxList::DapGetXchangeTxList(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetXchangeTxList::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
<<<<<<< HEAD
=======
#ifdef SIMULATOR_DEX
    QJsonArray resultOrders;
>>>>>>> d1514e3ce1a458a45b66005aafcdd8cb916e696e

    QJsonObject orderObj;

    orderObj.insert("tx_hash",
                    "0xB054F5CF08A37E3D917BC3560191FDF77F90C7DEE6911C84DCC1F3C639533814");
    orderObj.insert("order_hash",
                    "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
    orderObj.insert("price", "12.345678434543544354");
    orderObj.insert("available", "5678.346");
    orderObj.insert("limit", "3456789.39");
    orderObj.insert("side", "buy");
    orderObj.insert("tokenBuy", "TKN1");
    orderObj.insert("tokenSell", "TKN2");
    resultOrders.append(orderObj);

    orderObj.insert("tx_hash",
                    "0xB054F5CF08A37E3D917BC3560191FDF77F90C7DEE6911C84DCC1F3C639533814");
    orderObj.insert("order_hash",
                    "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
    orderObj.insert("price", "12345.34567");
    orderObj.insert("available", "5678234.346");
    orderObj.insert("limit", "3456789342.39");
    orderObj.insert("side", "sell");
    orderObj.insert("tokenBuy", "TKN2");
    orderObj.insert("tokenSell", "TKN1");
    resultOrders.append(orderObj);

    orderObj.insert("tx_hash",
                    "0xB054F5CF08A37E3D917BC3560191FDF77F90C7DEE6911C84DCC1F3C639533814");
    orderObj.insert("order_hash",
                    "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
    orderObj.insert("price", "12.345678434543544354");
    orderObj.insert("available", "5678.346");
    orderObj.insert("limit", "3456789.39");
    orderObj.insert("side", "buy");
    orderObj.insert("tokenBuy", "TKN1");
    orderObj.insert("tokenSell", "TKN2");
    resultOrders.append(orderObj);

    orderObj.insert("tx_hash",
                    "0xB054F5CF08A37E3D917BC3560191FDF77F90C7DEE6911C84DCC1F3C639533814");
    orderObj.insert("order_hash",
                    "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
    orderObj.insert("price", "12345.34567");
    orderObj.insert("available", "5678234.346");
    orderObj.insert("limit", "3456789342.39");
    orderObj.insert("side", "sell");
    orderObj.insert("tokenBuy", "TKN2");
    orderObj.insert("tokenSell", "TKN1");
    resultOrders.append(orderObj);

    orderObj.insert("tx_hash",
                    "0xB054F5CF08A37E3D917BC3560191FDF77F90C7DEE6911C84DCC1F3C639533814");
    orderObj.insert("order_hash",
                    "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
    orderObj.insert("price", "12.345678434543544354");
    orderObj.insert("available", "5678.346");
    orderObj.insert("limit", "3456789.39");
    orderObj.insert("side", "buy");
    orderObj.insert("tokenBuy", "TKN1");
    orderObj.insert("tokenSell", "TKN2");
    resultOrders.append(orderObj);

    orderObj.insert("tx_hash",
                    "0xB054F5CF08A37E3D917BC3560191FDF77F90C7DEE6911C84DCC1F3C639533814");
    orderObj.insert("order_hash",
                    "0x0FBB49D89EC5373CB9CB7091269E6560A788D955CA5A5A0684DD9D18167D6A23");
    orderObj.insert("price", "12345.34567");
    orderObj.insert("available", "5678234.346");
    orderObj.insert("limit", "3456789342.39");
    orderObj.insert("side", "sell");
    orderObj.insert("tokenBuy", "TKN2");
    orderObj.insert("tokenSell", "TKN1");
    resultOrders.append(orderObj);

    QJsonDocument resultDocument;
    resultDocument.setArray(resultOrders);

    return resultDocument.toJson();

#endif
    // get list of exchange transactions
    QVariant v_result = cmdList->getXchangeList(args);

    // if json :
    if(v_result.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        QJsonDocument docResult;
        return docResult.toJson();
    }

    // if string :
    QString result = v_result.toString();

    QRegularExpression rx(R"(^hash: (.+)\norderHash: (.+)\nvalue1: (([0-9].+) ([A-Za-z]\S.+))\nvalue2: (([0-9].+) ([A-Za-z]\S.+)))", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(result);

    QJsonArray arrOrders;

    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();

        QJsonObject orderObj;
        orderObj.insert("tx_hash", match.captured(1));
        orderObj.insert("order_hash", match.captured(2));
        orderObj.insert("value1", match.captured(4));
        orderObj.insert("token1", match.captured(5));
        orderObj.insert("value2", match.captured(7));
        orderObj.insert("token2", match.captured(8));
        arrOrders.append(orderObj);
    }

    QJsonDocument docResult;
    docResult.setArray(arrOrders);

    return docResult.toJson();
}
