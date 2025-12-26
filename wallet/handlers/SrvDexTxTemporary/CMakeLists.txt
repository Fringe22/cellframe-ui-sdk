project(dap-handlers-srvdextxtemp)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

add_library(${PROJECT_NAME} STATIC
    DapSrvDexOrderCreateTempCommand.cpp
    DapSrvDexOrderCreateTempCommand.h
    DapSrvDexOrderRemoveTempCommand.cpp
    DapSrvDexOrderRemoveTempCommand.h
    DapSrvDexOrderUpdateTempCommand.cpp
    DapSrvDexOrderUpdateTempCommand.h
    DapSrvDexPurchaseTempCommand.cpp
    DapSrvDexPurchaseTempCommand.h
    DapSrvDexPurchaseMultiTempCommand.cpp
    DapSrvDexPurchaseMultiTempCommand.h
    DapSrvDexPurchaseAutoTempCommand.cpp
    DapSrvDexPurchaseAutoTempCommand.h
    DapSrvDexCancelAllBySellerTempCommand.cpp
    DapSrvDexCancelAllBySellerTempCommand.h
    DapSrvDexMigrateTempCommand.cpp
    DapSrvDexMigrateTempCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::Core5Compat
    dap-handlers-base
    dap-handlers-factory
    dap-wallet-requests
)

