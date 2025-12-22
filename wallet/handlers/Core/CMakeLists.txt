project(dap-handlers-base)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

# Base command class - minimal dependencies
add_library(${PROJECT_NAME} STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapAbstractCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapAbstractCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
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







