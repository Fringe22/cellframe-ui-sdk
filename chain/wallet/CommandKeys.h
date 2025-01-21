#pragma once
#include <QString>

namespace Dap
{

struct NodeMode
{
    static const QString LOCAL_MODE;
    static const QString REMOTE_MODE;
};

struct CommandParamKeys
{
    static const QString NODE_MODE_KEY;
    static const QString RESULT_KEY;
    static const QString WALLET_ADDRESS_KEY;
    static const QString NETWORK_KEY;
    static const QString WALLET_NAME_KEY;
    static const QString LIMIT_KEY;
    static const QString OFFSET_KEY;
    static const QString NET_FEE_INFO_KEY;
};

struct WalletStatus
{
    static const QString NON_ACTIVE_KEY;
    static const QString ACTIVE_KEY;
};

}
