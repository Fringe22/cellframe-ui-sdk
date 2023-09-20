#ifndef TREEDICTIONARYBASE_H
#define TREEDICTIONARYBASE_H

#include <QObject>
#include <QMap>
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

struct TreeNode
{
    QString name = "";
    QHash<QString, TreeNode*> children;
    TreeNode* previousNode = nullptr;
    QMap<QString, int> orList;
    QStringList optionalList;
    QStringList data;
    QVector<QStringList> variantList;
};

class TreeDictionaryBase
{
public:
    TreeDictionaryBase();
    ~TreeDictionaryBase();

    TreeNode* getTree() const {return m_tree;}
    void setTree(TreeNode* tree) { m_tree = tree;}

    bool isTree() {return m_tree != nullptr;}

    QJsonObject getJSONTree();
    void dictionaryFromJSON(const QJsonObject &tree);
private:
    void recursiveTreeNodeFromJson(TreeNode* node, const QJsonObject &tree);
    QJsonObject recursiveGetJSONTree(TreeNode* node);
    QVector<QStringList> vectorStringListFromJson(const QJsonArray& json);
    QJsonArray vectorStringListToJson(const QVector<QStringList>& vec);
    QStringList stringListFromJson(const QJsonArray& json);
    QJsonArray stringListToJson(const QStringList& list);
    QMap<QString, int> intMapFromJson(const QJsonObject& json);
    QJsonObject intMapToJson(const QMap<QString, int>& map);

private:
    TreeNode* m_tree = nullptr;
};

#endif // TREEDICTIONARYBASE_H
