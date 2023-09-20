#ifndef HELPDICTIONARYCONTROLLER_H
#define HELPDICTIONARYCONTROLLER_H

#include <QString>
#include <QStringList>
#include "TreeDictionaryBase.h"


class HelpDictionaryController
{
public:
    HelpDictionaryController();
    ~HelpDictionaryController();

    void setDictionary(const QJsonObject &tree);
    bool isDictionary();

    QStringList getHelpList(const QString& text, int cursorPosition);
private:
    void getDictionary();

    QStringList getListVariants(const QString &text);

    inline bool isHasCorrList(const QStringList& currentList, const QStringList *testList) const;
    inline void variantList(const QStringList& currentList, QVector<const QStringList *>& currentVariants);

private:
    TreeDictionaryBase* m_treeDictionary = nullptr;
    TreeNode* m_currentNode = nullptr;
    QString m_cashText = "";
};

#endif // HELPDICTIONARYCONTROLLER_H
