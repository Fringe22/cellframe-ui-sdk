#ifndef CELLFRAMENODEQMLWRAPPER_H
#define CELLFRAMENODEQMLWRAPPER_H

#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "CellframeNode.h"

class CellframeNodeQmlWrapper : public QObject
{
    Q_OBJECT
public:
    explicit CellframeNodeQmlWrapper(QQmlApplicationEngine *engine, QObject *parent = nullptr);

    Q_PROPERTY (bool    nodeInstalled       READ nodeInstalled       NOTIFY nodeInstalledChange)
    Q_PROPERTY (bool    nodeServiceLoaded   READ nodeServiceLoaded   NOTIFY nodeServiceLoadedChange)
    Q_PROPERTY (bool    nodeRunning         READ nodeRunning         NOTIFY nodeRunningChange)
    Q_PROPERTY (QString nodeVersion         READ nodeVersion         NOTIFY nodeVersionChange)


    Q_INVOKABLE bool    nodeInstalled() const;
    Q_INVOKABLE bool    nodeServiceLoaded() const;
    Q_INVOKABLE bool    nodeRunning() const;
    Q_INVOKABLE QString nodeVersion() const;

private:
    QQmlApplicationEngine* m_engine;

signals:
    void nodeInstalledChange();
    void nodeServiceLoadedChange();
    void nodeRunningChange();
    void nodeVersionChange();
};

#endif // CELLFRAMENODEQMLWRAPPER_H
