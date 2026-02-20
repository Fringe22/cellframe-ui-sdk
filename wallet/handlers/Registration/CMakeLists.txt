project(dap-command-registrar)

add_library(${PROJECT_NAME} STATIC
    DapCommandRegistrar.h
    DapCommandRegistrar.cpp
    CommandRegistration.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    dap-handlers-factory
    dap-handlers-certificate
    dap-handlers-history
    dap-handlers-mempool
    dap-handlers-net
    dap-handlers-netsrv
    dap-handlers-node
    dap-handlers-poll
    dap-handlers-queue
    dap-handlers-remove
    dap-handlers-srvdex
    dap-handlers-srvstake
    dap-handlers-txcond
    dap-handlers-vpn
    dap-handlers-wallet
    dap-handlers-web3
    dap-handlers-xchange
    dap-handlers-transactions
    dap-handlers-misc
)
