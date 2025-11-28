QT += core network

include (../zip/zip.pri)
SOURCES += \
    $$PWD/DapLogHandler.cpp \
    $$PWD/DapLogger.cpp 

HEADERS += \
    $$PWD/DapLocationInfo.h \
    $$PWD/DapLogHandler.h \
    $$PWD/DapLogger.h 


INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/../zip