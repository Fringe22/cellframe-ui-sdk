#pragma once
#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>
#include <QMap>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QRegularExpressionMatchIterator>
#include "Helpers/DapPathDefines.h"
#include "node_globals/NodeGlobals.h"

#ifdef Q_OS_ANDROID
#include <QtCore>
#include <android/log.h>
#endif
#ifdef Q_OS_WIN
#include "registry.h"
#endif

#include "TreeDictionaryBase.h"

class HelpDictionaryServiceController : public QObject
{
    Q_OBJECT

    struct TmpDataStruct
    {
        QString paramName = "";
        TreeNode* node = nullptr;
        int layer = 0;
        int countOrList = 0;

        TmpDataStruct(const QString& name, TreeNode* node, const int layer, const int countOrList = 0);
    };

public:
    explicit HelpDictionaryServiceController(QObject *parent = nullptr);
    ~HelpDictionaryServiceController();

    QJsonDocument getJsonDictionary();
    QJsonDocument getNewJsonDictionary();

    void setNodeVersion(const QString& version, bool isUpdate = true);
    const QString& getNodeVersion() {return m_nodeVersion;}
private:
    void tryTestVersions();

    bool newDictionary();
    void onInit();
    TreeNode* creatDictionary();
    bool saveDictionary();
    bool loadDictionary();

    QMap<QString, QString> getRawData();

    QString requestToNode(QString cmd);
    QVector<QPair<QString, int>> findSubstrings(QString& input, const char openCurl = '[', const char closeCurl = ']');

    void mainParamParce(QString& str, QStringList &mainList
                        , QVector<TmpDataStruct> &params
                        , bool isNeedMain = true, int layer = 0, int orCount = 0);

private:
    QString *m_sCliPath;

    TreeDictionaryBase* m_treeDictionary = nullptr;
    QString m_nodeVersion = "";
    QString m_nodeVersionFromFile = "";

private: //const property
    const QString CMD_HELP = "help";
    QString test = QString(DAP_BRAND).toLower();

    const QString FILE_NAME = QString(Dap::UiSdkDefines::DEFAULT_DATA_PATH + "/dictionary.bin");
};

