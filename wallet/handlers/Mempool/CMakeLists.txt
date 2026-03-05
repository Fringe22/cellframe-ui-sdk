# Qt-free core: commands usable by both Service and GUI
add_library(dap-handlers-mempool-core STATIC
    MempoolCheckCommand.cpp
    MempoolCheckCommand.h
)

target_include_directories(dap-handlers-mempool-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(dap-handlers-mempool-core PUBLIC
    dap-log-cpp
    dap-json-cpp
    dap-handlers-base
    dap-handlers-factory
    dap-wallet-requests
)

# Full mempool library with Qt-dependent commands (GUI only)
project(dap-handlers-mempool)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} STATIC
    DapMempoolListCommand.cpp
    DapMempoolListCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        dap-handlers-mempool-core
        dap-handlers-history
    PRIVATE
        Qt6::Core
)







