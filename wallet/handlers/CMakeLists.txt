project(dap-wallet-handlers)

# Use the same Qt that was found by the root CMakeLists.txt
find_package(Qt6 COMPONENTS Core Gui Network Core5Compat Test REQUIRED)

add_library(${PROJECT_NAME} STATIC
    Wallet/DapWalletSharedInfoCommand.cpp)

file(GLOB_RECURSE SOURCES
    *.cpp
)

file(GLOB_RECURSE HEADERS
    *.h
)

# Exclude test files from main library
list(FILTER SOURCES EXCLUDE REGEX "Test/.*")
list(FILTER HEADERS EXCLUDE REGEX "Test/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/tests/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/tests/.*")

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
) 

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    Qt6::Network
    dap-ui-fs
    cellframe-node-interface
    dap-types
    sdk-interface
) 

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Test
    dap_core
    dap_crypto
    cellframe-node-interface
    dap-types
    cellframe-ui-appservice
    dap_compose
) 

# Enable testing
enable_testing()

# Add Transaction Commands tests subdirectory if any test type is enabled
if(BUILD_UNIT_TESTS OR BUILD_INTEGRATION_TESTS OR BUILD_E2E_TESTS OR
   BUILD_PERFORMANCE_TESTS OR BUILD_SECURITY_TESTS OR BUILD_FIXTURES_TESTS OR BUILD_UTILS_TESTS)
    add_subdirectory(Transactions/Commands/tests)
endif()
