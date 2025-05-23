cmake_minimum_required(VERSION 3.10)
project(httpclient)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Find dependencies
find_package(Qt6 COMPONENTS Core REQUIRED)

# Project sources
set(SOURCES
    HttpClient.cpp
)

set(HEADERS
    HttpClient.h
)

# Create library
add_library(${PROJECT_NAME} STATIC ${SOURCES} ${HEADERS})

# Get dap-sdk directories
add_definitions(-DDAP_SDK_USED)

if(NOT DEFINED DAP_SDK_HEADERS_PATH)
    set(DAP_SDK_HEADERS_PATH ${CMAKE_SOURCE_DIR}/cellframe-sdk)
endif()

# Include dap-sdk headers
target_include_directories(${PROJECT_NAME} PUBLIC
    ${DAP_SDK_HEADERS_PATH}/dap-sdk/core/include
    ${DAP_SDK_HEADERS_PATH}/dap-sdk/net/client/include
)

# Link Qt and dap-sdk libraries
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    dap_core
    dap_crypto
    dap_client
    dap_net_client
    dap_client_http
)

# Create standard example (official example from Examples.cpp)
option(BUILD_HTTPCLIENT_EXAMPLE "Build HttpClient example" OFF)

if(BUILD_HTTPCLIENT_EXAMPLE)
    add_executable(httpclient_example examples/Example.cpp)
    target_link_libraries(httpclient_example ${PROJECT_NAME} Qt6::Core)
endif()

# Create simple example (new easy-to-use example from SimpleExample.cpp)
option(BUILD_HTTPCLIENT_SIMPLE_EXAMPLE "Build HttpClient simple example" OFF)

if(BUILD_HTTPCLIENT_SIMPLE_EXAMPLE)
    # Make it a separate project with its own build
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/CMakeLists.txt.in
        ${CMAKE_BINARY_DIR}/httpclient_examples/CMakeLists.txt
        @ONLY
    )
    
    add_custom_target(httpclient_simple_example
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/httpclient_examples
        COMMAND ${CMAKE_COMMAND} -DCMAKE_PREFIX_PATH=${CMAKE_PREFIX_PATH} -S ${CMAKE_BINARY_DIR}/httpclient_examples -B ${CMAKE_BINARY_DIR}/httpclient_examples
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}/httpclient_examples
        COMMENT "Building HttpClient examples..."
    )
endif()

# Unit tests
option(BUILD_HTTPCLIENT_TESTS "Build HttpClient unit tests" OFF)
option(BUILD_HTTPCLIENT_STANDALONE_TESTS "Build standalone HttpClient tests (no dap-sdk dependency)" OFF)

if(BUILD_HTTPCLIENT_TESTS)
    find_package(Qt6 COMPONENTS Test Network REQUIRED)
    
    # Integration tests (require internet connection)
    add_executable(httpclient_tests tests/HttpClientTest.cpp)
    target_link_libraries(httpclient_tests
        ${PROJECT_NAME}
        Qt6::Core
        Qt6::Test
        Qt6::Network
    )
    
    # Mock tests (don't require internet connection)
    add_executable(httpclient_mock_tests tests/HttpClientMockTest.cpp)
    target_include_directories(httpclient_mock_tests PRIVATE
        ${DAP_SDK_HEADERS_PATH}/dap-sdk/core/include
        ${DAP_SDK_HEADERS_PATH}/dap-sdk/net/client/include
    )
    target_link_libraries(httpclient_mock_tests
        Qt6::Core
        Qt6::Test
        ${PROJECT_NAME}
    )
    
    # Add tests to CTest
    include(CTest)
    add_test(NAME HttpClientIntegrationTest COMMAND httpclient_tests)
    add_test(NAME HttpClientMockTest COMMAND httpclient_mock_tests)
endif()

# Standalone tests (no dap-sdk dependency)
if(BUILD_HTTPCLIENT_STANDALONE_TESTS)
    # Make it a separate project with its own build
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/standalone_tests.cmake
        ${CMAKE_BINARY_DIR}/httpclient_standalone_tests/CMakeLists.txt
        @ONLY
    )
    
    add_custom_target(httpclient_standalone_test
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/httpclient_standalone_tests
        COMMAND ${CMAKE_COMMAND} -DCMAKE_PREFIX_PATH=${CMAKE_PREFIX_PATH} -S ${CMAKE_BINARY_DIR}/httpclient_standalone_tests -B ${CMAKE_BINARY_DIR}/httpclient_standalone_tests
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}/httpclient_standalone_tests
        COMMENT "Building HttpClient standalone tests..."
    )
endif() 