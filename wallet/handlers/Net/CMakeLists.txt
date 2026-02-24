project(dap-handlers-net)

add_library(${PROJECT_NAME} STATIC
    DapGetFeeCommand.cpp
    DapGetFeeCommand.h
    DapGetListNetworksCommand.cpp
    DapGetListNetworksCommand.h
    DapGetNetworksStateCommand.cpp
    DapGetNetworksStateCommand.h
    DapGetNetworkStatusCommand.cpp
    DapGetNetworkStatusCommand.h
    DapNetIdCommand.cpp
    DapNetIdCommand.h
    DapNetworkGoToCommand.cpp
    DapNetworkGoToCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    dap-handlers-base
    dap-handlers-factory
    dap-log-cpp
    dap-json-cpp
)







