#include "DapPathDefines.h"
#include <QDir>

QString getPathOnMACOS(const QString& suffixPath, const QString& fileName, bool skipDirNewNew)
{
#if !defined(Q_OS_MACOS)
    qWarning() << "Fatal Error: not MACOS";
    return "";
#endif

    char * l_username = NULL;
    exec_with_ret(&l_username,"whoami|tr -d '\n'");
    if (!l_username)
    {
        qWarning() << "Fatal Error: Can't obtain username";
        return "";
    }
    QDir dirOld(QString("/Users/%1/Applications/Cellframe.app/Contents/Resources/%2").arg(l_username).arg(suffixPath));
    QDir dirNew(QString("/Applications/CellframeNode.app/Contents/Resources/%1").arg(suffixPath));
    QDir dirNewNew(QString("/Library/Application\ Support/CellframeNode/%1").arg(suffixPath));

    QDir existingDir;
    if(!skipDirNewNew && dirNewNew.exists())
        existingDir = dirNewNew;
    else if (dirNew.exists())
        existingDir = dirNew;
    else if (dirOld.exists())
        existingDir = dirOld;

    if (existingDir.exists())
    {
        if (!fileName.isEmpty())
        {
            QFileInfo fileNameToCheck(QString(existingDir.absolutePath() + "/%1").arg(fileName));
            if(fileNameToCheck.exists())
                return existingDir.absolutePath();
            else
                return "";
        }
        else
        {
            return existingDir.absolutePath();
        }
    }
    return "";
}
