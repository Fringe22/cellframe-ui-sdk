project(dap-handlers-web3)

find_package(Qt6 REQUIRED COMPONENTS Core Network Core5Compat)

file(GLOB SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/*.h)

add_library(${PROJECT_NAME} STATIC ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../DataManager
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../appservice
    # Include paths for WalletsManager (needed for getWalletsInfo())
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/DataManager
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::Core5Compat
    dap-handlers-base
    dap-handlers-factory
    cellframe-node-interface
)







