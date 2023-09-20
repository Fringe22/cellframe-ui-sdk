#include "HelpDictionaryController.h"
#include "qdebug.h"

HelpDictionaryController::HelpDictionaryController()
    :m_treeDictionary(new TreeDictionaryBase)
{}

HelpDictionaryController::~HelpDictionaryController()
{
    delete m_treeDictionary;
}

void HelpDictionaryController::setDictionary(const QJsonObject &tree)
{
    m_treeDictionary->dictionaryFromJSON(tree);
}

bool HelpDictionaryController::isDictionary()
{
    return m_treeDictionary->isTree();
}

QStringList HelpDictionaryController::getHelpList(const QString& text, int cursorPosition)
{

    return getListVariants(text);
}

QStringList HelpDictionaryController::getListVariants(const QString& text)
{
    QStringList resultList;
    QStringList list = text.split(' ');
    TreeNode* resultNode = m_treeDictionary->getTree();

    int size = list.size();
    int maxIndex = size - 1;
    QVector<const QStringList *> variants;
    QMap<QString, int> *mainOrList = nullptr;
    QStringList currentList;

    auto addToCurrListAndFilterVariants = [&currentList, &variants](const QString& name)
    {
        currentList.append(name);
        int size = variants.size();
        for(int index = size - 1; index >= 0; --index)
        {
            if(!variants[index]->contains(name))
            {
                variants.remove(index);
            }
        }
    };

    auto updateResulNode = [&currentList, &resultNode]()
    {
        QString mainName;
        for(const QString& name: currentList)
        {
            if(!name.contains('-'))
            {
                mainName = name;
            }
            else
            {
                break;
            }
        }

        for(int step = 0; step < 4; step++)
        {
            resultNode = resultNode->previousNode;

            if(!resultNode->variantList.isEmpty() && resultNode->name == mainName)
            {
                return;
            }
        }
    };

    for(int i = 0; i < size; i++)
    {
        if(variants.isEmpty() && !resultNode->variantList.isEmpty())
        {
            for(const auto& item: resultNode->variantList)
            {
                variants.append(&item);
            }
        }

        if(!resultNode->orList.isEmpty() && !mainOrList)
        {
            mainOrList = &resultNode->orList;
        }

        if(i < maxIndex)
        {
            if(resultNode->children.contains(list[i]))
            {
                resultNode = resultNode->children[list[i]];
                addToCurrListAndFilterVariants(resultNode->name);
                continue;
            }
            else if(!resultNode->data.isEmpty() && resultNode->children.isEmpty())
            {
                updateResulNode();
                continue;
            }
            else if(!resultNode->data.isEmpty() && !resultNode->children.isEmpty())
            {
                resultNode = resultNode->children[list[i]];
                addToCurrListAndFilterVariants(resultNode->name);
                continue;
            }
            else if(resultNode->data.isEmpty() && resultNode->children.isEmpty())
            {
                updateResulNode();
                resultNode = resultNode->children[list[i]];
                addToCurrListAndFilterVariants(resultNode->name);
                continue;
            }
        }
        else if(i == maxIndex)
        {
            if (list[i].isEmpty())
            {
                int testIndex = i - 1;
                if(testIndex >= 0 && list[testIndex] == resultNode->name
                    && resultNode->data.isEmpty() && resultNode->children.isEmpty())
                {
                    updateResulNode();
                }
                else if(--testIndex >= 0 && list[testIndex] == resultNode->name && !resultNode->data.isEmpty())
                {
                    updateResulNode();
                }
            }
            if(resultNode->data.isEmpty() && !resultNode->children.isEmpty())
            {
                QList<QString> tmpListKeys = resultNode->children.keys();
                for(const QString& key: tmpListKeys)
                {
                    if(key.contains(list[i]))
                    {
                        resultList.append(key);
                    }
                }
            }
            else if(!resultNode->data.isEmpty())
            {
                resultList.append(resultNode->data);
            }

            if(!variants.isEmpty())
            {
                for(int index = resultList.size() - 1 ; index >= 0; index--)
                {
                    bool isContain = false;
                    if(resultList[index].contains('<'))
                    {
                        continue;
                    }

                    for(int var = 0; var < variants.size(); var++)
                    {
                        if(variants[var] && variants[var]->contains(resultList[index]))
                        {
                            isContain = true;
                        }
                    }
                    if(!isContain)
                    {
                        resultList.removeAt(index);
                    }
                }
            } 

            for(const auto& item: list)
            {
                if(resultList.contains(item))
                {
                    resultList.removeOne(item);
                }

                if(mainOrList && mainOrList->contains(item))
                {
                    int number = mainOrList->value(item);
                    for(const QString& key: mainOrList->keys())
                    {
                        if(key == item)
                        {
                            continue;
                        }

                        if(mainOrList->value(key) == number)
                        {
                            resultList.removeOne(key);
                        }
                    }
                }
            }
        }
    }
    return resultList;
}

void HelpDictionaryController::variantList(const QStringList& currentList, QVector<const QStringList *>& currentVariants)
{
    int size = currentVariants.size();
    for(int index = size - 1; index >= 0; --index)
    {
        if(!isHasCorrList(currentList, currentVariants[index]))
        {
            currentVariants.remove(index);
        }
    }
}

bool HelpDictionaryController::isHasCorrList(const QStringList& currentList, const QStringList *testList) const
{
    for(const QString& item: currentList)
    {
        if(!testList->contains(item))
        {
            return false;
        }
    }
    return true;
}
