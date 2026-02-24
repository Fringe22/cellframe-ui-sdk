project(dap-handlers-web3)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

add_library(${PROJECT_NAME} STATIC
    DapBaseManagerCommand.cpp
    DapBaseManagerCommand.h
    DapGetListNetworkManager.cpp
    DapGetListNetworkManager.h
    DapGetListWalletManager.cpp
    DapGetListWalletManager.h
    DapGetWalletInfoManager.cpp
    DapGetWalletInfoManager.h
    DapGetWalletOutputsCommand.cpp
    DapGetWalletOutputsCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../DataManager
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../appservice
    # Include paths for WalletsManager (needed for getWalletsInfo())
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/DataManager
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::Core5Compat
    dap-handlers-base
    dap-handlers-factory
    cellframe-node-interface
    dap-wallet-requests
    dap-log-cpp
    dap-json-cpp
)







