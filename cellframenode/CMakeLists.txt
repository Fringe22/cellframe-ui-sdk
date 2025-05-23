project(cellframe-ui-cellframenode)
add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE SOURCES
    *.cpp
    *.cc
)

file(GLOB_RECURSE HEADERS
    *.h
)

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}) 

add_subdirectory(httpclient ${CMAKE_BINARY_DIR}/cellframe-ui-sdk/cellframenode/httpclient)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    Qt6::Network
    Qt6::Qml
    dap-ui-fs
    cellframe-ui-wallet
    httpclient
)