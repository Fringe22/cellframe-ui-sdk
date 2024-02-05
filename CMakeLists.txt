cmake_minimum_required(VERSION 3.16)

include(../cellframe-sdk/dap-sdk/cmake/OS_Detection.cmake)
project(DAP_UI_SDK_NATIVE CXX)

add_subdirectory(chain)
add_subdirectory(stream)
add_subdirectory(ui)

add_library(CellframeUiSdk::Stream ALIAS cellframeuisdk_chain)
#add_library(DapUiSdk::Stream ALIAS dapuisdk_stream)
#add_library(DapUiSdk::Zip ALIAS dapuisdk_zip)
