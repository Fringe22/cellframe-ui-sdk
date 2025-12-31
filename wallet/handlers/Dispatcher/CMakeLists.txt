project(dap-handlers-dispatcher)

find_package(Qt6 REQUIRED COMPONENTS Core)

# Command Dispatcher - lightweight coordinator with minimal dependencies
# Actual execution handlers are registered by higher-level modules
add_library(${PROJECT_NAME} STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/AppCommandDispatcher.h
    ${CMAKE_CURRENT_SOURCE_DIR}/AppCommandDispatcher.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/handlers
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    dap-handlers-base
    dap-handlers-factory
)
