project(dap-wallet-handlers)

find_package(Qt6 COMPONENTS Core Gui Network Core5Compat Test REQUIRED)

# ═══════════════════════════════════════════════════════════════════════════════
# MODULAR STRUCTURE - each subdirectory is a separate library
# ═══════════════════════════════════════════════════════════════════════════════

# Core module (DapAbstractCommand, IExecutionSession, CommandRegistry) - must be first
add_subdirectory(Core)

# Factory module (DapWorkerFactory, DapTaskRunner)
add_subdirectory(Factory)

# Dispatcher module (AppCommandDispatcher) - depends on Core and Factory
add_subdirectory(Dispatcher)

# Miscellaneous root-level commands
add_subdirectory(Misc)

# Command modules - depend on base and factory
add_subdirectory(Certificate)
add_subdirectory(CertificateManager)
add_subdirectory(History)
add_subdirectory(Mempool)
add_subdirectory(Net)
add_subdirectory(NetSrv)
add_subdirectory(Node)
add_subdirectory(Poll)
add_subdirectory(Queue)
add_subdirectory(Remove)
add_subdirectory(SrvDex)
add_subdirectory(SrvStake)
add_subdirectory(Transactions)
add_subdirectory(TxCond)
add_subdirectory(VPN)
add_subdirectory(Wallet)
add_subdirectory(Web3Commands)
add_subdirectory(Xchange)

# ═══════════════════════════════════════════════════════════════════════════════
# AGGREGATE LIBRARY - includes all modules for backward compatibility
# ═══════════════════════════════════════════════════════════════════════════════

add_library(${PROJECT_NAME} INTERFACE)

target_link_libraries(${PROJECT_NAME} INTERFACE
    dap-handlers-base
    dap-handlers-factory
    dap-command-registrar
    dap-handlers-dispatcher
    dap-handlers-misc
    dap-handlers-certificate
    dap-handlers-certificate-manager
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
    dap-handlers-transactions
    dap-handlers-txcond
    dap-handlers-vpn
    dap-handlers-wallet
    dap-handlers-web3
    dap-handlers-xchange
)

target_include_directories(${PROJECT_NAME} INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Tests
if(BUILD_UNIT_TESTS OR BUILD_INTEGRATION_TESTS OR BUILD_E2E_TESTS OR
   BUILD_PERFORMANCE_TESTS OR BUILD_SECURITY_TESTS OR BUILD_FIXTURES_TESTS OR BUILD_UTILS_TESTS)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Transactions/Commands/tests")
        add_subdirectory(Transactions/Commands/tests)
    endif()
endif()
