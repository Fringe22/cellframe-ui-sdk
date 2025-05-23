#pragma once

#include <QTest>
#include <QSignalSpy>
#include "Test/DapBaseTestClass.h"

class TestDapSrvStakeListKeysRequest : public DapBaseTestClass
{
    Q_OBJECT

private slots:
    void testRequestToNode_CompleteResponse();
};
