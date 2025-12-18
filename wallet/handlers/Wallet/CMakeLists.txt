project(dap-handlers-wallet)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

add_library(${PROJECT_NAME} STATIC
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
    DapWalletActivateOrDeactivateCommand.cpp
    DapWalletActivateOrDeactivateCommand.h
    DapWalletSharedInfoCommand.cpp
    DapWalletSharedInfoCommand.h
    DapWalletSharedListCommand.cpp
    DapWalletSharedListCommand.h
    DapGetWalletInfoCommand.cpp
    DapGetWalletInfoCommand.h
    DapGetWalletInfoQueueCommand.cpp
    DapGetWalletInfoQueueCommand.h
    DapCreateWalletNodeCommand.cpp
    DapCreateWalletNodeCommand.h
    DapGetListWalletsNodeCommand.cpp
    DapGetListWalletsNodeCommand.h
    DapMigrateWalletsCommand.cpp
    DapMigrateWalletsCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../TransactionQueue
    ${CMAKE_CURRENT_SOURCE_DIR}/../../DataManager
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../appservice
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::Core5Compat
    dap-handlers-base
    dap-handlers-factory
    sdk-interface
    cellframe-ui-appservice
)
