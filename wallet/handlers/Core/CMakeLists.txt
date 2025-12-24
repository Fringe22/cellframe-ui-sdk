project(dap-handlers-base)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

# Base command class and core execution infrastructure
add_library(${PROJECT_NAME} STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapAbstractCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapAbstractCommand.h
    # OperationContext moved to Helpers/ to avoid circular dependencies
    # Command execution core
    ${CMAKE_CURRENT_SOURCE_DIR}/ICommandDescriptor.h
    ${CMAKE_CURRENT_SOURCE_DIR}/ISessionQuota.h
    ${CMAKE_CURRENT_SOURCE_DIR}/IExecutionSession.h
    ${CMAKE_CURRENT_SOURCE_DIR}/IExecutionSession.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandRegistry.h
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandRegistry.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SessionRegistry.h
    ${CMAKE_CURRENT_SOURCE_DIR}/SessionRegistry.cpp
    # Quota serialization/deserialization
    ${CMAKE_CURRENT_SOURCE_DIR}/QuotaFactory.h
    ${CMAKE_CURRENT_SOURCE_DIR}/QuotaFactory.cpp
    # Session persistence
    ${CMAKE_CURRENT_SOURCE_DIR}/SessionPersistence.h
    ${CMAKE_CURRENT_SOURCE_DIR}/SessionPersistence.cpp
    # Command execution history
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandHistoryEntry.h
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandHistoryService.h
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandHistoryService.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/Helpers
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/Requests
    ${CMAKE_SOURCE_DIR}/cpp-cellframe/DapTypes
    ${CMAKE_SOURCE_DIR}/cpp-cellframe/SDKInterface
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::Core5Compat
    dap-wallet-helpers
    dap-wallet-requests
    dap-types
)
