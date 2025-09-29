cmake_minimum_required(VERSION 3.16)

project(web3-test-client VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required Qt components
find_package(Qt6 REQUIRED COMPONENTS Core Network Gui Core5Compat Qml)

# Enable Qt MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Add platform-specific definitions for Linux
if(UNIX AND NOT APPLE)
    add_definitions(-DDAP_OS_LINUX -DDAP_OS_UNIX)
    message(STATUS "Adding Linux platform definitions")
endif()

# Use Qt-based filesystem implementation instead of std::filesystem
add_definitions(-DUSE_QT_FILESYSTEM)

# Create executable
add_executable(${PROJECT_NAME})

# Source files
file(GLOB_RECURSE SOURCES
    src/*.cpp
    src/*.h
    dependencies/*.cpp
    dependencies/*.h
)

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES})

# Include directories (headers only, use compiled sdk-interface target)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/dependencies
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../cpp-cellframe/SDKInterface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../build/cpp-cellframe/SDKInterface
)

# Pull full SDK and Interfaces when building standalone
set(CELLFRAME_SDK_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../cellframe-sdk)
set(SDK_INTERFACE_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../cpp-cellframe/SDKInterface)

if(NOT TARGET cellframe-sdk)
  add_subdirectory(${CELLFRAME_SDK_SRC_DIR} ${CMAKE_CURRENT_BINARY_DIR}/cellframe-sdk)
endif()

if(NOT TARGET sdk-interface)
  add_subdirectory(${SDK_INTERFACE_SRC_DIR} ${CMAKE_CURRENT_BINARY_DIR}/sdk-interface)
endif()

# Link Qt libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Network
    sdk-interface
)

# Note: Using stub implementations instead of full Cellframe SDK
# This allows independent compilation without SDK dependencies

# Enable debug information
set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

message(STATUS "Configuring web3-test-client project")
message(STATUS "Qt version: ${Qt6_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
