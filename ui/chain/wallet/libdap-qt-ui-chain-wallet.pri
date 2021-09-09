QT += core qml

INCLUDEPATH += $$PWD $$PWD/../

win32{
    QMAKE_CXXFLAGS +=  -mno-ms-bitfields
}

DISTFILES +=

HEADERS += \

    $$PWD/DapSystemTrayIcon.h 

SOURCES += \

    $$PWD/DapSystemTrayIcon.cpp \




