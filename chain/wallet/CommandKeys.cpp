#include "CommandKeys.h"

namespace Dap
{

const QString NodeMode::LOCAL_MODE = "local";
const QString NodeMode::REMOTE_MODE = "remote";

const QString CommandParamKeys::NODE_MODE_KEY = "nodeMode";
const QString CommandParamKeys::RESULT_KEY = "result";
const QString CommandParamKeys::WALLET_ADDRESS_KEY = "walletAddress";
const QString CommandParamKeys::NETWORK_KEY = "network";
const QString CommandParamKeys::WALLET_NAME_KEY = "walletName";
const QString CommandParamKeys::LIMIT_KEY = "limit";
const QString CommandParamKeys::OFFSET_KEY = "offset";
const QString CommandParamKeys::NET_FEE_INFO_KEY = "netFeeInfo";

const QString WalletStatus::NON_ACTIVE_KEY = "non-Active";
const QString WalletStatus::ACTIVE_KEY = "Active";

}
