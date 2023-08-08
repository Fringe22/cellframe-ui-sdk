#include "WordsBook.h"


WordsBook::WordsBook(QString cliPath, QObject *parent)
    : QObject{parent}
    , m_sCliPath(cliPath)
{

#ifdef Q_OS_LINUX
    m_pathWords = QString("/opt/%1/data/wordsBook.ini").arg(DAP_BRAND_LO);
#elif defined Q_OS_MACOS
    mkdir("/tmp/Cellframe-Dashboard_data",0777);
    m_pathWords = QString("/tmp/Cellframe-Dashboard_data/wordsBook.ini");
#elif defined Q_OS_WIN
    m_pathWords = QString("%1/%2/data/wordsBook.ini").arg(regGetUsrPath()).arg(DAP_BRAND);
#endif
    isInit = false;

}

void WordsBook::updateValues()
{
    _getWallets();
    _getCerts();
    _getChains();
    _getMempoolTokens();
}

void WordsBook::initBook()
{
    updateValues();

    if(!isInit)
    {
        cliDataPreparation();

        if(words.count() > 0)
        {
            isInit = true;
        }
    }

}

void WordsBook::cliDataPreparation()
{
    QFile file(m_pathWords);

    if(file.exists())
    {
        if(file.open(QIODevice::ReadOnly))
        {
            QDataStream in(&file);
            in.setVersion(QDataStream::Qt_5_15);
            in >> cliData;
            file.close();
        }

        if(!cliData.length())
        {
            file.remove();
            QString result = cmdCommand("help")[1];
            parseAllCommands(result);
        }
    }
    else
    {
        QString result = cmdCommand("help")[1];
        parseAllCommands(result);

        if(file.open(QIODevice::WriteOnly))
        {
            QDataStream out(&file);
            out.setVersion(QDataStream::Qt_5_15);
            out << cliData;
            file.close();
        }
    }

    for(auto command : cliData)
        parseAllCommandsParams(command);
}

QString WordsBook::rightOrCommand(QString command, int i)
{
    int count = 0;
    int k = i;
    while (true)
    {
        if (i - 1 < 0)
            return "";
        if (command[i] == ']' || command[i] == '}')
            ++count;

        if (command[i] == '[' || command[i] == '{')
        {
            if (count == 0)
                break;
            --count;
        }
        --i;
    }
    command = command.remove(i + 1, k - i);
    return command;
}

QString WordsBook::leftOrCommand(QString command, int i)
{
    int count = 0;
    int k = i;
    int j = 0;
    while (true)
    {
        if (i+1 > command.length())
            return "";
        if (command[i] == ']' || command[i] == '}')
        {
            if (count == 0)
                break;
            --count;
        }

        if (command[i] == '[' || command[i] == '{')
            ++count;
        ++i;
    }

    command = command.remove(k, i - k);
    return command;
}

void WordsBook::parseAllCommands(const QString &asAnswer)
{
    QString str = asAnswer;
    str = str.right(str.size() - 21);

    QStringList _commands = str.split("\n");

    for (int i = 0; i < _commands.length(); ++i)
    {
        QStringList tmp = _commands[i].split(":");
        if (!tmp.empty() && tmp[0] != "" && tmp[0] != "\r")
        {
            commands.append(tmp[0]);
            QStringList result = cmdCommand("help " + tmp[0]);

            cliData.append(result);
        }
    }
}

void WordsBook::parseAllCommandsParams(const QStringList &asAnswer)
{
    QString command = asAnswer[0];
    command = command.right(command.length() - 5);

    QString str = asAnswer[1];

    str = str.right(str.size());

    QStringList _commands = str.split("\n");

    for (int i = 1; i < _commands.length(); ++i)
    {
        if (!_commands[i].startsWith("\t") && _commands[i] != "" && _commands[i] != "\r" && _commands[i][0].isLower() && _commands[i] != "s" && _commands[i] != "g" && _commands[i] != "n")
        {
            if (_commands[i].contains("\t"))
                _commands[i] = _commands[i].split('\t')[0];

            if (_commands[i].contains("\r"))
                _commands[i] = _commands[i].split('\r')[0];
            {
                parsedCommands.clear();
                parseTree(_commands[i]);
                parsedCommands.removeDuplicates();
                for (int j = 0; j < parsedCommands.length(); ++j)
                {
                    QStringList s = parsedCommands[j].split(" ");
                    s.removeAll("");
                    words[command].append(s);
                }
            }
        }
    }
}

void WordsBook::parseTree(QString command)
{
    bool containsValue = command.contains("<mempool_token_ticker>") ||  command.contains("<chain_name>") || command.contains("<priv_cert_name>") || command.contains("<pub_cert_name>") || command.contains("<net_name>") || command.contains("<wallet_name>") || command.contains("<token_ticker>");
    if (!command.contains("[") && !command.contains("|") && !containsValue)
    {
        command = command.remove('{');
        command = command.remove('}');

        if (!(!command.contains(" ") || (command.count(" ") == 1 && command.endsWith(" "))))
        {
            for (int i = 0; i < command.length(); ++i)
                if (command[i] == ' ' && command[i - 1] == ' ')
                {
                    command.remove(i, 1);
                    if(i - 1 < 0)
                        break;
                    --i;
                }

            parsedCommands.append(command);
        }
        return;
    }
    else
        if (command.contains("|"))
        {
            for (int i = 0; i < command.length(); ++i)
            {
                if (command[i] == '|'/* && count == 0*/)
                {
                    parseTree(leftOrCommand(command, i));
                    parseTree(rightOrCommand(command, i));
                }
            }
        }
        else
            if (command.contains("[") || command.contains("]"))
            {
                int count = 0;
                int leftIndex = 0;
                for (int i = 0; i < command.length(); ++i)
                {
                    if (command[i] == '[' && count == 0)
                        leftIndex = i;

                    if (command[i] == ']' && count == 1)
                    {
                        QString delCommand = command;
                        delCommand = delCommand.remove(leftIndex, i - leftIndex + 1);
                        parseTree(delCommand);

                        QString isCommand = command.remove(i, 1);
                        isCommand = isCommand.remove(leftIndex, 1);
                        parseTree(isCommand);

                        if(i > command.length()-1)
                            break;
                    }

                    if (command[i] == '[')
                        ++count;

                    if (command[i] == ']')
                        --count;
                }
            }
            else
                if (command.contains("<") || command.contains(">"))
                {
                    if (command.contains("<priv_cert_name>"))
                    {
                        QStringList certsList = getPrivCerts();

                        QString sCommand = command;
                        int idx = sCommand.indexOf("<priv_cert_name>");
                        QString s = sCommand.remove(idx, 16);
                        if(!certsList.isEmpty())
                        {
                            for (int i = 0; i < certsList.length(); ++i)
                            {
                                QString rS = s;
                                rS = rS.insert(idx, certsList[i]);
                                parseTree(rS);
                            }
                        }
                        QString rS = s;
                        rS = rS.insert(idx, "<empty>");
                        parseTree(rS);
                    }
                    else
                        if (command.contains("<pub_cert_name>"))
                        {
                            QStringList certsList = getPubCerts();

                            QString sCommand = command;
                            int idx = sCommand.indexOf("<pub_cert_name>");
                            QString s = sCommand.remove(idx, 15);
                            if(!certsList.isEmpty())
                            {
                                for (int i = 0; i < certsList.length(); ++i)
                                {
                                    QString rS = s;
                                    rS = rS.insert(idx, certsList[i]);
                                    parseTree(rS);
                                }
                            }
                            QString rS = s;
                            rS = rS.insert(idx, "<empty>");
                            parseTree(rS);
                        }
                        else
                            if (command.contains("<net_name>"))
                            {
                                QStringList netList = getNetworks();
                                QString sCommand = command;
                                int idx = sCommand.indexOf("<net_name>");
                                QString s = sCommand.remove(idx, 10);
                                if(!netList.isEmpty())
                                {
                                    for (int i = 0; i < netList.length(); ++i)
                                    {
                                        QString rS = s;
                                        rS = rS.insert(idx, netList[i]);
                                        parseTree(rS);
                                    }
                                }
                                QString rS = s;
                                rS = rS.insert(idx, "<empty>");
                                parseTree(rS);
                            }
                            else
                                if (command.contains("<wallet_name>"))
                                {
                                    QStringList walletList = getWallets();
                                    QString sCommand = command;
                                    int idx = sCommand.indexOf("<wallet_name>");
                                    QString s = sCommand.remove(idx, 13);
                                    if(!walletList.isEmpty())
                                    {
                                        for (int i = 0; i < walletList.length(); ++i)
                                        {
                                            QString rS = s;
                                            rS = rS.insert(idx, walletList[i]);
                                            parseTree(rS);
                                        }
                                    }
                                    QString rS = s;
                                    rS = rS.insert(idx, "<empty>");
                                    parseTree(rS);
                                }
                                else
                                    if (command.contains("<token_ticker>"))
                                    {
                                        QStringList tokenList = getTokens();
                                        QString sCommand = command;
                                        int idx = sCommand.indexOf("<token_ticker>");
                                        QString s = sCommand.remove(idx, 14);
                                        if(!tokenList.isEmpty())
                                        {
                                            for (int i = 0; i < tokenList.length(); ++i)
                                            {
                                                QString rS = s;
                                                rS = rS.insert(idx, tokenList[i]);
                                                parseTree(rS);
                                            }
                                        }
                                        QString rS = s;
                                        rS = rS.insert(idx, "<empty>");
                                        parseTree(rS);
                                    }
                                    else
                                        if (command.contains("<mempool_token_ticker>"))
                                        {
                                            QStringList tokenList = getAllMempoolTokens();
                                            QString sCommand = command;
                                            int idx = sCommand.indexOf("<mempool_token_ticker>");
                                            QString s = sCommand.remove(idx, 22);
                                            if(!tokenList.isEmpty())
                                            {
                                                for (int i = 0; i < tokenList.length(); ++i)
                                                {
                                                    QString rS = s;
                                                    rS = rS.insert(idx, tokenList[i]);
                                                    parseTree(rS);
                                                }
                                            }
                                            QString rS = s;
                                            rS = rS.insert(idx, "<empty>");
                                            parseTree(rS);
                                        }
                                        else
                                            if (command.contains("<chain_name>"))
                                            {
                                                QStringList chaintList = getAllChains();
                                                QString sCommand = command;
                                                int idx = sCommand.indexOf("<chain_name>");
                                                QString s = sCommand.remove(idx, 12);
                                                if(!chaintList.isEmpty())
                                                {
                                                    for (int i = 0; i < chaintList.length(); ++i)
                                                    {
                                                        QString rS = s;
                                                        rS = rS.insert(idx, chaintList[i]);
                                                        parseTree(rS);
                                                    }
                                                }
                                                QString rS = s;
                                                rS = rS.insert(idx, "<empty>");
                                                parseTree(rS);
                                            }
                                            else return;
                }
                else
                    return;
}

QVariantList WordsBook::getTreeWords(QString value)
{

    QStringList list = value.split(" ");

    QVariantList res;

    if (value == "")
        return res;

    QVariantMap map;

    QStringList checkChainList;

    if (list.length() == 1)
    {
        for (int i = 0; i < commands.length(); ++i)
            if (commands[i].startsWith(value))
            {
                map["word"] = QVariant::fromValue(commands[i]);
                checkChainList.append(commands[i]);
                map["str"] = QVariant::fromValue(commands[i] + " ");
                res.append(map);
            }
        return res;
    }


    QString key = list[0];
    commandTree *tree = &words[key];

    for (int i = 1; i < list.length(); ++i)
    {
        for (int j = 0; j < tree->children.length(); ++j)
            if (tree->children[j]->data == list[i])
            {
                tree = tree->children[j];
                break;
            }
    }

    if (!value.endsWith(tree->data))
    {
        int k = value.length() - 1;
        while (value[k] != " ")
            --k;
        value = value.left(k);
    }

    bool isAllWord = false;

    for (int i = 0; i < tree->children.length(); ++i)
    {
        QString str = tree->children[i]->data;
        if (str.startsWith(" "))
            str.remove(0, 1);

        if (str != "" && str != " " && (str.startsWith(list[list.length() - 1]) || tree->data == list[list.length() - 1]))
        {
            if (str == list[list.length() - 1])
                isAllWord = true;
            map["word"] = QVariant::fromValue(str);
            checkChainList.append(str);
            if (!value.endsWith(" "))
                value += " ";
            map["str"] = QVariant::fromValue(value + str);
            res.append(map);
        }
    }


    //    QStringList chainsList = getAllChains();
    //    bool isEqual = false;

    //    if (checkChainList.length() == chainsList.length() && checkChainList.length() != 0 && value.contains("-net"))
    //    {
    //        isEqual = true;
    //        for (int k = 0; k < checkChainList.length(); ++k)
    //            if (!checkChainList.contains(chainsList[k]))
    //                isEqual = false;
    //    }

    //    if (isEqual)
    //    {
    //        int idx = value.indexOf("-net") + 5;
    //        while (value[idx] == " ")
    //            ++idx;

    //        QString netName = "";
    //        while (value[idx] != " ")
    //        {
    //            netName.push_back(value[idx]);
    //            ++idx;
    //        }

    //        QStringList netChains = getChainsByNetwork(netName);
    //        QVariantList chainsRes;

    //        for (int k = 0; k < res.length(); ++k)
    //        {
    //            if (netChains.contains(res[k].toMap()["word"].toString()))
    //                chainsRes.append(res[k]);
    //        }

    //        return chainsRes;
    //    }

    //    QStringList netsList = getNetworks();
    //    bool isNetEqual = false;

    //    if (checkChainList.length() == netsList.length() && checkChainList.length() != 0 && value.contains("-chain"))
    //    {
    //        isNetEqual = true;
    //        for (int k = 0; k < checkChainList.length(); ++k)
    //            if (!checkChainList.contains(netsList[k]))
    //                isNetEqual = false;
    //    }

    //    if (isNetEqual)
    //    {
    //        int idx = value.indexOf("-chain") + 7;
    //        while (value[idx] == " ")
    //            ++idx;

    //        QString chainName = "";
    //        while (value[idx] != " ")
    //        {
    //            chainName.push_back(value[idx]);
    //            ++idx;
    //        }

    //        QStringList chainNets = getNetworkByChain(chainName);
    //        QVariantList netsRes;

    //        for (int k = 0; k < res.length(); ++k)
    //        {
    //            if (chainNets.contains(res[k].toMap()["word"].toString()))
    //                netsRes.append(res[k]);
    //        }

    //        return netsRes;
    //    }

    return res;
}

void WordsBook::_getCerts()
{
    pubCerts.clear();
    privCerts.clear();
    QDir pubDir(PUB_CERT_PATH);
    pubDir.setFilter(QDir::Files | QDir::Hidden);
    QStringList files = pubDir.entryList();
    for (int i = 0; i < files.length(); ++i)
    {
        QString s = files[i].remove(".dcert");
        if (s != "." && s != "..")
            pubCerts.append(s);
    }

    QDir privDir(PRIV_CERT_PATH);
    privDir.setFilter(QDir::Files | QDir::Hidden);
    files = privDir.entryList();
    for (int i = 0; i < files.length(); ++i)
    {
        QString s = files[i].remove(".dcert");
        if (s != "." && s != "..")
            privCerts.append(s);
    }
}

void WordsBook::_getChains()
{
    chains.clear();
    chainNets.clear();

    QString command = QString("%1 net list chains").arg(CLI_PATH);
    QString result = cmdCommand(command)[1];

    result = result.remove("Networks:\n\t");
    result = result.remove(":");
    result = result.remove("\n");
    result = result.remove("\r");
    QStringList list = result.split("\t");
    list.removeAll("");

    if (list.isEmpty())
        return;

    QString netKey = list[0];
    QStringList chainList;

    for (int i = 1; i < list.length(); ++i)
    {
        if (!networks.contains(list[i]))
        {
            chainList.append(list[i]);
            chains.append(list[i]);
            if (chainNets.keys().contains(list[i]))
                chainNets[list[i]].append(netKey);
            else
                chainNets.insert(list[i], {netKey});
        }
        else
        {
            netChains.insert(netKey, chainList);
            chainList.clear();
            netKey = list[i];
        }
    }
    netChains.insert(netKey, chainList);
    chains.removeDuplicates();
    for (int i = 0; i < chainNets.keys().length(); ++i)
    {
        chainNets[chainNets.keys()[i]].removeDuplicates();
    }
}

void WordsBook::_getMempoolTokens()
{
    mempoolTokens.clear();
    for (int i = 0; i < networks.length(); ++i)
    {
        QString command = QString("%1 ledger list coins -net %2").arg(CLI_PATH).arg(networks[i]);
        QString result = cmdCommand(command)[1];

        QStringList list = result.split("\n");
        QStringList resList;

        for (int j = 0; j < list.length(); ++j)
            if (list[j].contains("Token name"))
                resList.append(list[j]);

        for (int j = 0; j < resList.length(); ++j)
        {
            int k = 12;
            QString tokenName = "";
            while (resList[j][k] != '\'')
            {
                tokenName += resList[j][k];
                ++k;
            }
            resList[j] = tokenName;
        }
        mempoolTokens.insert(networks[i], resList);
    }
}

void WordsBook::_getWallets()
{
    wallets.clear();
    QStringList netlist;

    QString result = cmdCommand(QString("net list"))[1];

    if (!result.contains("Socket connection err") &&
        result.contains("Networks:"))
    {
        result.remove(' ');
        result.remove('\r');
        result.remove('\t');
        result.remove("Networks:");
        if(!(result.isEmpty() || result.isNull() || result.contains('\'')))
            netlist = result.split('\n', QString::SkipEmptyParts);
    }
    else
        qWarning() << "Net list ERROR! Result:" << result;

    networks = netlist;

    QString res = cmdCommand(QString("wallet list"))[1];
    res.remove("\r");
    QRegularExpression rx(R"(^Wallet: (\S+)( (\S+))?)", QRegularExpression::MultilineOption);
    QRegularExpressionMatchIterator itr = rx.globalMatch(res);
    while (itr.hasNext())
    {
        QRegularExpressionMatch match = itr.next();
        if(match.captured(3).contains("Backup") || match.captured(3).contains("non-Active"))
            continue;

        QString walletName = match.captured(1);

        wallets.append(walletName);

        for (QString net: netlist)
        {
            QByteArray result_tokens = cmdCommand(QString("wallet info -w %1 -net %2")
                                                      .arg(walletName)
                                                      .arg(net))[1].toStdString().data();
#ifdef Q_OS_WIN
            QRegularExpression regex(R"(^wallet: (\S+)\r\naddr: (\S+)\r\nnetwork: (\S+)\r\nbalance:)");
#else
            QRegularExpression regex(R"(^wallet: (\S+)\naddr: (\S+)\nnetwork: (\S+)\nbalance:)");
#endif
            QRegularExpressionMatch match = regex.match(result_tokens);
            if (!match.hasMatch())
                qWarning() << "Wallet: " << walletName << "Can't parse result" << result_tokens;
            else
            {
                QString network = match.captured(3);
                if (network != net)
                    continue;

                QRegularExpression balanceRegex1(R"((\d+.\d+) \((\d+)\) (\w+))");
                QRegularExpression balanceRegex2(R"((\d+.) \((\d+)\) (\w+))");
                QRegularExpressionMatchIterator matchIt1 = balanceRegex1.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt2 = balanceRegex2.globalMatch(result_tokens);
                QRegularExpressionMatchIterator matchIt = matchIt1.hasNext() ? matchIt1 : matchIt2;

                while (matchIt.hasNext())
                {
                    QRegularExpressionMatch match = matchIt.next();
                    tokens.append(match.captured(3));
                }
            }
        }
    }
}

QStringList WordsBook::getAllMempoolTokens()
{
    QStringList res = {};
    for (int i = 0; i < mempoolTokens.keys().length(); ++i)
    {
        res += mempoolTokens[mempoolTokens.keys()[i]];
    }
    return res;
}

WordsBook::commandTree WordsBook::commandTree::append(QStringList command)
{
    int i = 1;
    if (this->data == "")
    {
        this->data = command[0];
    }

    commandTree *tree = this;
    bool flag = true;

    while (flag)
    {
        if (tree->children.length() == 0 || i == command.length())
            break;
        for (int j = 0; j < tree->children.length(); ++j)
            if (tree->children[j]->data == command[i])
            {
                tree = tree->children[j];
                ++i;
                break;
            }
            else
                if (j == tree->children.length() - 1)
                    flag = false;
    }

    for (int j = i; j < command.length(); ++j)
    {
        commandTree *tmp = new commandTree;
        tmp->data = command[j];
        tree->children.append(tmp);
        tree = tmp;
    }

    return *this;
}

void WordsBook::commandTree::debugTree(commandTree *tree)
{
    qDebug() << "papa" << tree->data;

    if (tree->children.length() == 0)
    {
        return;
    }

    for (int i = 0; i < tree->children.length(); ++i)
    {
        qDebug() << "chichi" << tree->children[i]->data;
    }

    for (int i = 0; i < tree->children.length(); ++i)
    {
        debugTree(tree->children[i]);
    }
}

QStringList WordsBook::cmdCommand(QString cmd)
{
    QProcess process;
    QString command = QString("%1 %2").arg(m_sCliPath).arg(cmd);
    process.start(command);
    process.waitForFinished(10000);
    //    QStringList result = QString::fromLatin1(process.readAll());
    QStringList result;
    result.append(cmd);
    result.append(QString::fromLatin1(process.readAll()));

    return result;
}
