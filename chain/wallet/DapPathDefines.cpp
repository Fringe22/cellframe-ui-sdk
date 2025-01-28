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

#ifdef Q_OS_WIN
LONG GetDWORDRegKey(HKEY hKey, const std::wstring &strValueName, DWORD &nValue, DWORD nDefaultValue)
{
    nValue = nDefaultValue;
    DWORD dwBufferSize(sizeof(DWORD));
    DWORD nResult(0);
    LONG nError = ::RegQueryValueExW(hKey,
                                     strValueName.c_str(),
                                     0,
                                     NULL,
                                     reinterpret_cast<LPBYTE>(&nResult),
                                     &dwBufferSize);
    if (ERROR_SUCCESS == nError)
    {
        nValue = nResult;
    }
    return nError;
}

LONG GetBoolRegKey(HKEY hKey, const std::wstring &strValueName, bool &bValue, bool bDefaultValue)
{
    DWORD nDefValue((bDefaultValue) ? 1 : 0);
    DWORD nResult(nDefValue);
    LONG nError = GetDWORDRegKey(hKey, strValueName.c_str(), nResult, nDefValue);
    if (ERROR_SUCCESS == nError)
    {
        bValue = (nResult != 0) ? true : false;
    }
    return nError;
}

LONG GetStringRegKey(HKEY hKey, const std::wstring &strValueName, std::wstring &strValue, const std::wstring &strDefaultValue)
{
    strValue = strDefaultValue;
    WCHAR szBuffer[512];
    DWORD dwBufferSize = sizeof(szBuffer);
    ULONG nError;
    nError = RegQueryValueExW(hKey, strValueName.c_str(), 0, NULL, (LPBYTE)szBuffer, &dwBufferSize);
    if (ERROR_SUCCESS == nError)
    {
        strValue = szBuffer;
    }
    return nError;
}
#endif
