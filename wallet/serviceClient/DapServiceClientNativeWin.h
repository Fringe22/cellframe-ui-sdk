#ifndef DAPSERVICECLIENTNATIVEWIN_H
#define DAPSERVICECLIENTNATIVEWIN_H
#ifdef _WIN32

#include "DapServiceClientNativeAbstract.h"

class DapServiceClientNativeWin : public DapServiceClientNativeAbstract
{
public:
    DapServiceClientNativeWin(const QString& asServiceName);
    ~DapServiceClientNativeWin() override;
    bool isServiceRunning() override;
    DapServiceError serviceStart() override;
    DapServiceError serviceRestart() override;

    DapServiceError serviceStop() override;
    DapServiceError serviceInstallAndRun() override;
};
#endif

#endif // DAPSERVICECLIENTNATIVEWIN_H
