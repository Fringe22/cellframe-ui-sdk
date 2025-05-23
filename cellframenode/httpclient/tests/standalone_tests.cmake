cmake_minimum_required(VERSION 3.10)
project(httpclient_standalone_tests)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Find Qt packages - добавляем путь поиска Qt
set(CMAKE_PREFIX_PATH @CMAKE_PREFIX_PATH@)
find_package(Qt6 COMPONENTS Core Test REQUIRED)

# Mock definitions to avoid DAP SDK dependencies
add_definitions(-DDAP_CLIENT_HTTP_MOCK)

# Copy test file from source
configure_file(
    @CMAKE_CURRENT_SOURCE_DIR@/tests/HttpClientStandaloneTest.cpp
    ${CMAKE_CURRENT_BINARY_DIR}/HttpClientStandaloneTest.cpp
    COPYONLY
)

# Create test executable
add_executable(httpclient_standalone_test
    ${CMAKE_CURRENT_BINARY_DIR}/HttpClientStandaloneTest.cpp
)

# Link with Qt
target_link_libraries(httpclient_standalone_test
    Qt6::Core
    Qt6::Test
)

# Enable testing with CTest
enable_testing()
add_test(NAME HttpClientStandaloneTest COMMAND httpclient_standalone_test) 