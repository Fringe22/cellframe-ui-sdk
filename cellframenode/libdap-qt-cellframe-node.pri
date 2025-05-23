QT += network gui qml

HEADERS += \
        $$PWD/CellframeNode.h  \
        $$PWD/httplib.h \
        $$PWD/node_globals/NodeGlobals.h \
        $$PWD/notify/NotificationChannelLocalSocketImpl.h  \
        $$PWD/notify/NotificationChannelTcpSocketImpl.h \
        $$PWD/CellframeNodeQmlWrapper.h \
        $$PWD/httpclient/HttpClient.h

SOURCES += \
        $$PWD/CellframeNode.cpp          \
        $$PWD/CellframeNodeQmlWrapper.cpp \
        $$PWD/httplib.cc \
        $$PWD/node_globals/NodeGlobals.cpp \
        $$PWD/notify/NotificationChannelLocalSocketImpl.cpp  \
        $$PWD/notify/NotificationChannelTcpSocketImpl.cpp \
        $$PWD/httpclient/HttpClient.cpp

unix:!android:!macos {
    HEADERS += $$PWD/os/linux/CellframeNodeLinuxImpl.h \
               $$PWD/fs_based/CellframeNodeFsBasedImpl.h

    SOURCES += $$PWD/os/linux/CellframeNodeLinuxImpl.cpp \
               $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp

    
}

android {
    HEADERS += $$PWD/os/linux/CellframeNodeLinuxImpl.h \
               $$PWD/fs_based/CellframeNodeFsBasedImpl.h

    SOURCES += $$PWD/os/linux/CellframeNodeLinuxImpl.cpp \
               $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp
}

win32: {
    HEADERS += $$PWD/os/windows/CellframeNodeWindowsImpl.h \
                $$PWD/fs_based/CellframeNodeFsBasedImpl.h
                
    SOURCES += $$PWD/os/windows/CellframeNodeWindowsImpl.cpp \ 
                $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp


}

macos: {
    HEADERS += $$PWD/os/macos/CellframeNodeMacosImpl.h \
                $$PWD/fs_based/CellframeNodeFsBasedImpl.h
                
    SOURCES += $$PWD/os/macos/CellframeNodeMacosImpl.cpp \ 
                $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp
}


INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/httpclient

INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/core/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/crypto/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/io/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/wallet/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/core/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/net/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/net/server/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/3rdparty
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/io
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/global-db/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/chain/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/modules/common
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/net/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/net/srv/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/modules/wallet/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/net/server/http_server/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/net/server/http_server/http_client/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/net/client/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/modules/wallet
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/net/server/json_rpc/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/json-rpc/include

INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/modules/node/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/modules/gdb/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/cellframe-sdk/modules/mempool/include
INCLUDEPATH += $$CELLFRAME_SDK_ROOT/dap-sdk/modules/plugins/include

unix:!android {
    INCLUDEPATH += /usr/include
    INCLUDEPATH += /usr/local/include
}
