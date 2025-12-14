# QR Scanner Module for Cellframe Applications
#
# Provides QR code scanning functionality:
# - QR decoding from image files (DapQrDecoder)
# - Camera-based real-time scanning (DapQrCameraScanner, mobile only)
# - Abstract interfaces for pluggable implementations
#
# Includes ZXing-cpp library for QR code decoding

# ZXing-cpp configuration (bundled with this module)
set(BUILD_WRITERS OFF CACHE BOOL "" FORCE)
set(BUILD_READERS ON CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(zxing-cpp)

set(QRSCANNER_SOURCES
    IDapQrDecoder.h
    IDapQrCameraScanner.h
    DapQrDecoder.h
    DapQrDecoder.cpp
    DapQrCameraScanner.h
    DapQrCameraScanner.cpp
)

add_library(dap-qrscanner STATIC ${QRSCANNER_SOURCES})

target_include_directories(dap-qrscanner PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Core dependencies
target_link_libraries(dap-qrscanner PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    ZXing::ZXing
)

# Camera support for mobile platforms
if(ANDROID OR IOS)
    target_compile_definitions(dap-qrscanner PUBLIC CAMERA_SCANNER_ENABLED)
    target_link_libraries(dap-qrscanner PUBLIC
        Qt6::Multimedia
    )
endif()

# Android-specific
if(ANDROID)
    target_link_libraries(dap-qrscanner PUBLIC
        Qt6::CorePrivate
    )
endif()

target_compile_definitions(dap-qrscanner PUBLIC
    QT_DEPRECATED_WARNINGS
)
