cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

project(cellframeuisdk_chain CXX)

qt_standard_project_setup()

find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core5Compat)
find_package(Qt6 REQUIRED COMPONENTS Network)

file(GLOB DAP_UI_SDK_VPN_CORE_NATIVE_SRC  ./ch/chain/net/srv/*.cpp ./ch/chain/net/srv/vpn/*.cpp)
file(GLOB DAP_UI_SDK_VPN_CORE_NATIVE_HDR ./ch/chain/net/srv/*.h ./ch/chain/net/srv/vpn/*.h)

add_library(${PROJECT_NAME} STATIC ${DAP_UI_SDK_VPN_CORE_NATIVE_SRC} ${DAP_UI_SDK_VPN_CORE_NATIVE_HDR})
target_include_directories(${PROJECT_NAME} PUBLIC ./ch/chain/net/srv/ ./ch/chain/net/srv/vpn/ )

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Network)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core5Compat)
target_link_libraries(${PROJECT_NAME} PRIVATE dap_core)
target_link_libraries(${PROJECT_NAME} PRIVATE dap_chain)
target_link_libraries(${PROJECT_NAME} PRIVATE dap_chain_common)

target_link_libraries(${PROJECT_NAME} PRIVATE DapUiSdk::Stream)
target_link_libraries(${PROJECT_NAME} PRIVATE DapUiSdk::Crypto)
target_link_libraries(${PROJECT_NAME} PRIVATE DapUiSdk::Core)
target_link_libraries(${PROJECT_NAME} PRIVATE DapUiSdk::Vpn::Client)



message("[*] CELLFRAME-UI-SDK: include stream")