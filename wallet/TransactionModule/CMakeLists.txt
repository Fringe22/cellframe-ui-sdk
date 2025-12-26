# Enable Qt features
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt packages
find_package(Qt6 COMPONENTS Core Widgets REQUIRED)

# Add UIFormatters as separate library first (used by TransactionQueue)
add_subdirectory(UIFormatters)

# Find all source and header files recursively (excluding Test and UIFormatters directories)
file(GLOB_RECURSE DAP_WALLET_TRANSACTION_MODULE_SOURCES
    *.cpp
)

file(GLOB_RECURSE DAP_WALLET_TRANSACTION_MODULE_HEADERS
    *.h
)

# Exclude test files and UIFormatters (they have their own library) from the main library
list(FILTER DAP_WALLET_TRANSACTION_MODULE_SOURCES EXCLUDE REGEX ".*/Test/.*")
list(FILTER DAP_WALLET_TRANSACTION_MODULE_HEADERS EXCLUDE REGEX ".*/Test/.*")
list(FILTER DAP_WALLET_TRANSACTION_MODULE_SOURCES EXCLUDE REGEX ".*/UIFormatters/.*")
list(FILTER DAP_WALLET_TRANSACTION_MODULE_HEADERS EXCLUDE REGEX ".*/UIFormatters/.*")

# Create library
add_library(dap-wallet-transaction-module STATIC 
    ${DAP_WALLET_TRANSACTION_MODULE_SOURCES}
    ${DAP_WALLET_TRANSACTION_MODULE_HEADERS}
)

# Set include directories
target_include_directories(dap-wallet-transaction-module
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/handlers
)

# Link dependencies
target_link_libraries(dap-wallet-transaction-module
    PUBLIC
        Qt6::Core
        Qt6::Widgets
        cellframe-ui-appservice
        dap_core
        dap_crypto
        dap-types
        dap-wallet-helpers
        dap-wallet-handlers
        dap-wallet-transaction-assistent
        dap-wallet-transaction-queue
        dap-wallet-data-manager
        dap-node-globals
        dap-ui-formatters
) 
