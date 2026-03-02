project(dap-handlers-transactions)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

add_library(${PROJECT_NAME} STATIC
    DapTransactionBaseCommand.cpp
    DapTransactionBaseCommand.h
    base/DapAbstractTransactionCommand.cpp
    base/DapAbstractTransactionCommand.h
    Commands/DapTxCond.cpp
    Commands/DapTxCond.h
    Commands/DapTxCondRefill.cpp
    Commands/DapTxCondRefill.h
    Commands/DapTxCondRemove.cpp
    Commands/DapTxCondRemove.h
    Commands/DapTxCreate.cpp
    Commands/DapTxCreate.h
    Commands/DapTxJson.cpp
    Commands/DapTxJson.h
    Commands/DapTxDexOrderCreate.cpp
    Commands/DapTxDexOrderCreate.h
    Commands/DapTxDexOrderRemove.cpp
    Commands/DapTxDexOrderRemove.h
    Commands/DapTxDexPurchase.cpp
    Commands/DapTxDexPurchase.h
    Commands/DapTxOrderStaker.cpp
    Commands/DapTxOrderStaker.h
    Commands/DapTxStakeDelegate.cpp
    Commands/DapTxStakeDelegate.h
    Commands/DapTxStakeInvalidate.cpp
    Commands/DapTxStakeInvalidate.h
    Commands/DapTxStakeLock.cpp
    Commands/DapTxStakeLock.h
    Commands/DapTxStakeTake.cpp
    Commands/DapTxStakeTake.h
    Commands/DapTxVote.cpp
    Commands/DapTxVote.h
    Commands/DapTxVoting.cpp
    Commands/DapTxVoting.h
    Commands/DapTxSharedHold.cpp
    Commands/DapTxSharedHold.h
    Commands/DapTxSharedRefill.cpp
    Commands/DapTxSharedRefill.h
    Commands/DapTxSharedSign.cpp
    Commands/DapTxSharedSign.h
    Commands/DapTxSharedTake.cpp
    Commands/DapTxSharedTake.h
    Commands/SrvDex/DapTxSrvDexOrderCreate.cpp
    Commands/SrvDex/DapTxSrvDexOrderCreate.h
    Commands/SrvDex/DapTxSrvDexOrderRemove.cpp
    Commands/SrvDex/DapTxSrvDexOrderRemove.h
    Commands/SrvDex/DapTxSrvDexOrderUpdate.cpp
    Commands/SrvDex/DapTxSrvDexOrderUpdate.h
    Commands/SrvDex/DapTxSrvDexPurchase.cpp
    Commands/SrvDex/DapTxSrvDexPurchase.h
    Commands/SrvDex/DapTxSrvDexPurchaseMulti.cpp
    Commands/SrvDex/DapTxSrvDexPurchaseMulti.h
    Commands/SrvDex/DapTxSrvDexPurchaseAuto.cpp
    Commands/SrvDex/DapTxSrvDexPurchaseAuto.h
    Commands/SrvDex/DapTxSrvDexCancelAll.cpp
    Commands/SrvDex/DapTxSrvDexCancelAll.h
    Commands/SrvDex/DapTxSrvDexMigrate.cpp
    Commands/SrvDex/DapTxSrvDexMigrate.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/base
    ${CMAKE_CURRENT_SOURCE_DIR}/Commands
    ${CMAKE_CURRENT_SOURCE_DIR}/Commands/SrvDex
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_SOURCE_DIR}/cellframe-sdk/modules/compose/include
    ${CMAKE_SOURCE_DIR}/cpp-cellframe/NodeInterface
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::Core5Compat
    dap-handlers-base
    dap-handlers-factory
    sdk-interface
    cellframe-node-interface
    dap_compose
)

# Tests are added from main handlers CMakeLists.txt
