cmake_minimum_required(VERSION 3.16)

find_package(Qt6 COMPONENTS Core Test Network Core5Compat REQUIRED)

add_library(dap_test_base STATIC
    DapBaseTestClass.cpp
    DapBaseTestClass.h
)

target_link_libraries(dap_test_base
    PUBLIC
    Qt6::Core
    Qt6::Test
    dap-wallet-helpers
)

target_include_directories(dap_test_base
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet
)

set_target_properties(dap_test_base PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
) 