HEADERS += \
        $$PWD/CellframeNode.h  \
        $$PWD/CellframeNodeQmlWrapper.h

SOURCES += \
        $$PWD/CellframeNode.cpp          \
        $$PWD/CellframeNodeQmlWrapper.cpp

linux: {
    HEADERS += $$PWD/os/linux/CellframeNodeLinuxImpl.h \
                $$PWD/fs_based/CellframeNodeFsBasedImpl.h

    SOURCES += $$PWD/os/linux/CellframeNodeLinuxImpl.cpp \ 
                $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp
    LIBS += -lstdc++fs
}

win32: {
    HEADERS += $$PWD/os/windows/CellframeNodeWindowsImpl.h \
                $$PWD/fs_based/CellframeNodeFsBasedImpl.h
                
    SOURCES += $$PWD/os/windows/CellframeNodeWindowsImpl.cpp \ 
                $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp

    LIBS += -lstdc++fs

}

macos: {
    HEADERS += $$PWD/os/macos/CellframeNodeMacosImpl.h \
                $$PWD/fs_based/CellframeNodeFsBasedImpl.h
                
    SOURCES += $$PWD/os/macos/CellframeNodeMacosImpl.cpp \ 
                $$PWD/fs_based/CellframeNodeFsBasedImpl.cpp
}


INCLUDEPATH += $$PWD
