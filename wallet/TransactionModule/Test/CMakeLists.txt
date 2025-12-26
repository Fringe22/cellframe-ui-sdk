cmake_minimum_required(VERSION 3.16)

# Include guard
if(TRANSACTION_MODULE_TEST_INCLUDED)
    return()
endif()
set(TRANSACTION_MODULE_TEST_INCLUDED TRUE)

find_package(Qt6 COMPONENTS Core Test Widgets REQUIRED)

set(CMAKE_BUILD_TYPE Debug)
add_compile_options(-g)

get_filename_component(PARENT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
get_filename_component(MODULE_NAME ${PARENT_DIR} NAME)

message(STATUS "TransactionModule Test - Module name: ${MODULE_NAME}")

# Create test library for common test utilities
set(TEST_LIB_NAME "test_${MODULE_NAME}")

add_library(${TEST_LIB_NAME} STATIC
    # Add common test utilities here if needed
)

target_link_libraries(${TEST_LIB_NAME}
    PUBLIC
    Qt6::Core
    Qt6::Test
    Qt6::Widgets
    dap_test_base
    dap-wallet-transaction-module
    dap-wallet-helpers
    dap-types
    cellframe-ui-appservice
)

target_include_directories(${TEST_LIB_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/handlers
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/TransactionModule
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/TransactionModule/UIFormatters
)

set_target_properties(${TEST_LIB_NAME} PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Create test executables for each test file
file(GLOB_RECURSE TEST_HEADERS 
    ${CMAKE_CURRENT_SOURCE_DIR}/test_*.h
)

foreach(TEST_HEADER ${TEST_HEADERS})
    get_filename_component(TEST_NAME ${TEST_HEADER} NAME_WE)
    string(REGEX REPLACE "^test_" "" CLEAN_TEST_NAME ${TEST_NAME})
    
    set(TEST_TARGET_NAME "${TEST_LIB_NAME}_${CLEAN_TEST_NAME}")
    
    if(NOT TARGET ${TEST_TARGET_NAME})
        get_filename_component(TEST_DIR ${TEST_HEADER} DIRECTORY)
        set(TEST_SOURCE "${TEST_DIR}/${TEST_NAME}.cpp")
        
        if(NOT EXISTS ${TEST_SOURCE})
            message(WARNING "Source file not found: ${TEST_SOURCE}")
            continue()
        endif()
        
        message(STATUS "Creating test target: ${TEST_TARGET_NAME}")
        
        add_executable(${TEST_TARGET_NAME} 
            ${TEST_HEADER}
            ${TEST_SOURCE}
        )
        
        target_link_libraries(${TEST_TARGET_NAME}
            PRIVATE
            ${TEST_LIB_NAME}
        )
        
        target_include_directories(${TEST_TARGET_NAME}
            PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_SOURCE_DIR}
            ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet
            ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/handlers
            ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/TransactionModule
            ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/TransactionModule/UIFormatters
        )
        
        add_test(NAME "TransactionModule_${CLEAN_TEST_NAME}" COMMAND ${TEST_TARGET_NAME})
        
        set_target_properties(${TEST_TARGET_NAME} PROPERTIES 
            FOLDER "Tests/TransactionModule"
            AUTOMOC ON
            CXX_STANDARD 17
            CXX_STANDARD_REQUIRED ON
        )
    endif()
endforeach()

# Provide summary
message(STATUS "TransactionModule Tests configured successfully")

