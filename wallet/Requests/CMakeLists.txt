cmake_minimum_required(VERSION 3.16)
project(dap-wallet-requests)

add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE ALL_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Response/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RequestValidator/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RequestValidator/SrvDex/*.cpp
)

file(GLOB_RECURSE ALL_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Response/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/RequestValidator/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/RequestValidator/SrvDex/*.h
)

list(FILTER ALL_SOURCES EXCLUDE REGEX "Test/.*")
list(FILTER ALL_HEADERS EXCLUDE REGEX "Test/.*")

target_sources(${PROJECT_NAME} 
    PRIVATE 
    ${ALL_SOURCES}
    ${ALL_HEADERS}
)

target_include_directories(${PROJECT_NAME} 
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/cpp-cellframe/SDKInterface
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    dap_core
    dap_crypto
    dap-json-cpp
    cellframe-node-interface
    dap-types
    dap-wallet-helpers-core
    dap_compose
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

enable_testing()
