# Qt-free wallet commands (Service + GUI)
add_library(dap-handlers-wallet-core STATIC
    DapCreateWalletCommand.cpp
    DapCreateWalletCommand.h
    DapGetListWalletsAppCommand.cpp
    DapGetListWalletsAppCommand.h
    DapGetWalletAddressCommand.cpp
    DapGetWalletAddressCommand.h
    DapRemoveWalletCommand.cpp
    DapRemoveWalletCommand.h
    DapCreatePassForWallet.cpp
    DapCreatePassForWallet.h
    DapMoveWalletCommand.cpp
    DapMoveWalletCommand.h
    DapWalletSharedInfoCommand.cpp
    DapWalletSharedInfoCommand.h
    DapWalletSharedListCommand.cpp
    DapWalletSharedListCommand.h
    DapGetWalletInfoCommand.cpp
    DapGetWalletInfoCommand.h
    DapCreateWalletNodeCommand.cpp
    DapCreateWalletNodeCommand.h
    DapGetListWalletsNodeCommand.cpp
    DapGetListWalletsNodeCommand.h
    DapMigrateWalletsCommand.cpp
    DapMigrateWalletsCommand.h
)

target_include_directories(dap-handlers-wallet-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../TransactionQueue
    ${CMAKE_CURRENT_SOURCE_DIR}/../../DataManager
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../appservice
)

target_link_libraries(dap-handlers-wallet-core PUBLIC
    dap-log-cpp
    dap-json-cpp
    dap-handlers-base
    dap-handlers-factory
    sdk-interface
)

# Full wallet library with Qt-dependent commands (GUI only)
project(dap-handlers-wallet)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} STATIC
    DapGetWalletInfoQueueCommand.cpp
    DapGetWalletInfoQueueCommand.h
    DapWalletActivateOrDeactivateCommand.cpp
    DapWalletActivateOrDeactivateCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../TransactionQueue
    ${CMAKE_CURRENT_SOURCE_DIR}/../../DataManager
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../appservice
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        dap-handlers-wallet-core
    PRIVATE
        Qt6::Core
)







