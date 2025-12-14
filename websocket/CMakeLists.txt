# Generic WebSocket Module for Cellframe Wallet
#
# Provides reusable WebSocket client with:
# - Automatic reconnection with exponential backoff
# - Ping/pong keepalive
# - Worker thread wrapper for background operation

set(WEBSOCKET_SOURCES
    DapWsTypes.h
    DapWsClient.h
    DapWsClient.cpp
    DapWsClientWorker.h
    DapWsClientWorker.cpp
)

add_library(dap-websocket STATIC ${WEBSOCKET_SOURCES})

target_include_directories(dap-websocket PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(dap-websocket PUBLIC
    Qt6::Core
    Qt6::Network
    Qt6::WebSockets
)

target_compile_definitions(dap-websocket PUBLIC
    QT_DEPRECATED_WARNINGS
)

