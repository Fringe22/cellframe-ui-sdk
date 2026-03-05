#pragma once
#include <QObject>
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

    QJsonDocument buildDictionaryFromRawData(const QMap<QString, QString>& rawData);

    void setNodeVersion(const QString& version, bool isUpdate = true);
    const QString& getNodeVersion() {return m_nodeVersion;}

signals:
    void dictionaryNeedsUpdate();

private:
    void tryTestVersions();

    bool buildAndSave(const QMap<QString, QString>& rawData);
    void onInit();
    TreeNode* creatDictionary(const QMap<QString, QString>& rawData);
    bool saveDictionary();
    bool loadDictionary();

    QVector<QPair<QString, int>> findSubstrings(QString& input, const char openCurl = '[', const char closeCurl = ']');

    void mainParamParce(QString& str, QStringList &mainList
                        , QVector<TmpDataStruct> &params
                        , bool isNeedMain = true, int layer = 0, int orCount = 0);

private:
    TreeDictionaryBase* m_treeDictionary = nullptr;
    QString m_nodeVersion = "";
    QString m_nodeVersionFromFile = "";

    const QString FILE_NAME = QString::fromStdString(Dap::UiSdkDefines::DEFAULT_DATA_PATH) + "/dictionary.bin";
};

