# QR Scanner Module for Cellframe Applications
#
# Provides QR code scanning functionality:
# - QR decoding from image files (DapQrDecoder)
# - Camera-based real-time scanning (DapQrCameraScanner, mobile only)
# - Native high-performance scanner (DapNativeQrScanner, mobile only)
# - Abstract interfaces for pluggable implementations
#
# Includes ZXing-cpp library for QR code decoding (fallback/gallery)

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
    DapNativeQrScanner.h
    DapNativeQrScanner.cpp
)

# Add iOS-specific sources
if(IOS)
    list(APPEND QRSCANNER_SOURCES
        ${CMAKE_SOURCE_DIR}/os/ios/IOSQrScanner.h
        ${CMAKE_SOURCE_DIR}/os/ios/IOSQrScanner.mm
    )
endif()

add_library(dap-qrscanner STATIC ${QRSCANNER_SOURCES})

target_include_directories(dap-qrscanner PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# iOS: Include iOS headers directory
if(IOS)
    target_include_directories(dap-qrscanner PUBLIC
        ${CMAKE_SOURCE_DIR}/os/ios
    )
endif()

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
    target_compile_definitions(dap-qrscanner PUBLIC NATIVE_QR_SCANNER_ENABLED)
    target_link_libraries(dap-qrscanner PUBLIC
        Qt6::Multimedia
    )
endif()

# Android-specific
if(ANDROID)
    target_link_libraries(dap-qrscanner PUBLIC
        Qt6::CorePrivate
    )
    
    # Add Java sources to gradle build
    # ML Kit dependencies are added in build.gradle.kts
    message(STATUS "Android QR Scanner: ML Kit enabled")
endif()

# iOS-specific
if(IOS)
    # Link Vision and AVFoundation frameworks
    find_library(VISION_FRAMEWORK Vision REQUIRED)
    find_library(AVFOUNDATION_FRAMEWORK AVFoundation REQUIRED)
    find_library(COREIMAGE_FRAMEWORK CoreImage REQUIRED)
    
    target_link_libraries(dap-qrscanner PUBLIC
        ${VISION_FRAMEWORK}
        ${AVFOUNDATION_FRAMEWORK}
        ${COREIMAGE_FRAMEWORK}
    )
    
    # Enable ARC for Objective-C++ files
    set_source_files_properties(
        ${CMAKE_SOURCE_DIR}/os/ios/IOSQrScanner.mm
        PROPERTIES COMPILE_FLAGS "-fobjc-arc"
    )
    
    message(STATUS "iOS QR Scanner: Vision Framework enabled")
endif()

target_compile_definitions(dap-qrscanner PUBLIC
    QT_DEPRECATED_WARNINGS
)
