project(dap-handlers-misc)

find_package(Qt6 REQUIRED COMPONENTS Core)

# Root-level handler files (miscellaneous commands)
#       It is compiled in main app instead
set(MISC_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapActivateClientCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapBlockCountCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapBlockListSignedCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapCheckUrlWithHttpClient.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapCreateOrderValidatorCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapCreateVPNOrder.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapExportLogCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapGetHistoryExecutedCmdCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapHelpDictionaryCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapGetListTokensCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapLedgerTxHashCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapRunCmdCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapSaveHistoryExecutedCmdCommand.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapUpdateLogsCommand.cpp
)

set(MISC_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/../CommandType.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapActivateClientCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapBlockCountCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapBlockListSignedCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapCheckUrlWithHttpClient.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapCreateOrderValidatorCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapCreateVPNOrder.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapExportLogCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapGetHistoryExecutedCmdCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapHelpDictionaryCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapGetListTokensCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapLedgerTxHashCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapRunCmdCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapSaveHistoryExecutedCmdCommand.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../DapUpdateLogsCommand.h
)

add_library(${PROJECT_NAME} STATIC ${MISC_SOURCES} ${MISC_HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../autocomplete
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    dap-handlers-base
    dap-handlers-factory
    httpclient
    dap-node-globals
    dap-log-cpp
    dap-json-cpp
    dap-wallet-requests
    cellframe-node-interface
)
