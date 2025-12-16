# QR Scanner Module for Cellframe Applications
#
# Cross-platform barcode/QR code scanning using Qt Multimedia and ZXing-cpp.
# No native code required - pure C++/Qt implementation for Android and iOS.
#
# Components:
# - DapBarcodeReader: QML component for real-time camera scanning
# - DapBarcode: Result type with decoded data and position
# - DapFrameConverter: Video frame to ZXing format converter
#
# Usage in QML:
#   import DapQrScanner 1.0
#   DapBarcodeReader { videoSink: videoOutput.videoSink; onBarcodeFound: ... }

cmake_minimum_required(VERSION 3.16)

# Project definition (for standalone builds)
if(NOT CMAKE_PROJECT_NAME)
    project(DapQrScanner VERSION 1.0 LANGUAGES CXX)
endif()

# ZXing-cpp configuration (bundled with this module)
set(BUILD_WRITERS OFF CACHE BOOL "" FORCE)
set(BUILD_READERS ON CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(zxing-cpp)

# Library sources
set(QRSCANNER_SOURCES
    DapBarcode.h
    DapFrameConverter.h
    DapFrameConverter.cpp
    DapBarcodeReader.h
    DapBarcodeReader.cpp
)

add_library(dap-qrscanner STATIC ${QRSCANNER_SOURCES})

target_include_directories(dap-qrscanner PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Enable Qt6 features
set_target_properties(dap-qrscanner PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Core dependencies (always required)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml)
target_link_libraries(dap-qrscanner PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    ZXing::ZXing
)

# Multimedia support (required for camera scanning)
find_package(Qt6 COMPONENTS Multimedia)
if(Qt6Multimedia_FOUND)
    target_link_libraries(dap-qrscanner PUBLIC Qt6::Multimedia)
    target_compile_definitions(dap-qrscanner PUBLIC DAP_QRSCANNER_MULTIMEDIA)
    message(STATUS "DapQrScanner: Qt Multimedia enabled")
else()
    message(STATUS "DapQrScanner: Qt Multimedia not found, camera scanning disabled")
endif()

# Platform-specific configurations
if(ANDROID)
    # Android: CorePrivate needed for some JNI interactions
    find_package(Qt6 COMPONENTS CorePrivate)
    if(Qt6CorePrivate_FOUND)
        target_link_libraries(dap-qrscanner PUBLIC Qt6::CorePrivate)
    endif()
    message(STATUS "DapQrScanner: Android build")
endif()

if(IOS)
    message(STATUS "DapQrScanner: iOS build")
endif()

# Compiler warnings
target_compile_definitions(dap-qrscanner PUBLIC
    QT_DEPRECATED_WARNINGS
)
