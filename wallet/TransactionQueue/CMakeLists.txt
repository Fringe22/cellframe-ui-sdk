project(dap-wallet-transaction-queue)

find_package(Qt6 COMPONENTS Core Gui Network Core5Compat REQUIRED)

add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE SOURCES
    *.cpp
    ../Helpers/DapHashGenerator.cpp
)

file(GLOB_RECURSE HEADERS
    *.h
    ../Helpers/DapHashGenerator.h
)

# Exclude test files from the main library
list(FILTER SOURCES EXCLUDE REGEX "tests/.*")
list(FILTER HEADERS EXCLUDE REGEX "tests/.*")

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} 
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../Helpers
    ${CMAKE_CURRENT_SOURCE_DIR}/../TransactionModule
) 

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    Qt6::Network
    dap_core
    dap_crypto
    cellframe-node-interface
    dap-types
    cellframe-ui-appservice
    dap_compose
    dap-node-globals
    dap-ui-formatters
    dap-notifications
    PUBLIC
    dap-wallet-helpers
)

# Add tests subdirectory if any test type is enabled
if(BUILD_UNIT_TESTS OR BUILD_INTEGRATION_TESTS OR BUILD_E2E_TESTS OR
   BUILD_PERFORMANCE_TESTS OR BUILD_SECURITY_TESTS OR BUILD_FIXTURES_TESTS OR BUILD_UTILS_TESTS)
    add_subdirectory(tests)
endif()