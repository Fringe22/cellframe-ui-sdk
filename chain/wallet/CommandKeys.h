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
};

}
