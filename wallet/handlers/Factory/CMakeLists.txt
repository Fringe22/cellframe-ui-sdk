project(dap-handlers-factory)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} STATIC
    DapWorkerFactory.cpp
    DapWorkerFactory.h
    DapTaskRunner.cpp
    DapTaskRunner.h
    CommandRegistration.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    dap-handlers-base
    dap-log-cpp
    dap-json-cpp
)

# Separate target for command registration to avoid circular dependencies
# (command modules depend on dap-handlers-factory, so factory cannot depend on them)
add_library(dap-command-registrar STATIC
    DapCommandRegistrar.h
    DapCommandRegistrar.cpp
)

target_include_directories(dap-command-registrar PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(dap-command-registrar PUBLIC
    ${PROJECT_NAME}
    dap-handlers-certificate
    dap-handlers-history
    dap-handlers-mempool
    dap-handlers-net
    dap-handlers-netsrv
    dap-handlers-node
    dap-handlers-poll
    dap-handlers-queue
    dap-handlers-remove
    dap-handlers-srvstake
    dap-handlers-txcond
    dap-handlers-vpn
    dap-handlers-wallet
    dap-handlers-web3
    dap-handlers-xchange
    dap-handlers-transactions
    dap-handlers-misc
)
