project(dap-handlers-srvdex)

add_library(${PROJECT_NAME} STATIC
    DapGetSrvDexPairsCommand.cpp
    DapGetSrvDexPairsCommand.h
    DapGetSrvDexOrdersCommand.cpp
    DapGetSrvDexOrdersCommand.h
    DapGetSrvDexOrderBookCommand.cpp
    DapGetSrvDexOrderBookCommand.h
    DapGetSrvDexStatusCommand.cpp
    DapGetSrvDexStatusCommand.h
    DapGetSrvDexMarketRateCommand.cpp
    DapGetSrvDexMarketRateCommand.h
    DapGetSrvDexTvlCommand.cpp
    DapGetSrvDexTvlCommand.h
    DapGetSrvDexSpreadCommand.cpp
    DapGetSrvDexSpreadCommand.h
    DapGetSrvDexVolumeCommand.cpp
    DapGetSrvDexVolumeCommand.h
    DapGetSrvDexSlippageCommand.cpp
    DapGetSrvDexSlippageCommand.h
    DapGetSrvDexHistoryCommand.cpp
    DapGetSrvDexHistoryCommand.h
    DapGetSrvDexFindMatchesCommand.cpp
    DapGetSrvDexFindMatchesCommand.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    dap-log-cpp
    dap-json-cpp
    dap-handlers-base
    dap-handlers-factory
)

