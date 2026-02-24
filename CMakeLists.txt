cmake_minimum_required(VERSION 3.16)
project(cellframe-ui-sdk)

# Qt configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt packages
find_package(Qt6 REQUIRED COMPONENTS 
    Core
    Gui
    Widgets
    Quick
    Qml
    Svg
    Network
    WebSockets
    Core5Compat
)

# Create the main library
add_library(${PROJECT_NAME} STATIC)

# Add subdirectories for components
add_subdirectory(websocket)  # Generic WebSocket module (must be before wallet)
add_subdirectory(qrscanner)  # QR code scanning module
add_subdirectory(../cpp-cellframe/DapLogCpp ${CMAKE_BINARY_DIR}/DapLogCpp)
add_subdirectory(../cpp-cellframe/json_sdk_6.0/json ${CMAKE_BINARY_DIR}/dap_json)
add_subdirectory(../cpp-cellframe/DapJsonCpp ${CMAKE_BINARY_DIR}/DapJsonCpp)
add_subdirectory(genericModel)
add_subdirectory(wallet)
add_subdirectory(web3_api)
add_subdirectory(../cpp-cellframe/fs ${CMAKE_BINARY_DIR}/fs)
add_subdirectory(../cpp-cellframe/httpclient ${CMAKE_BINARY_DIR}/httpclient)

# HttpClient tests are already included via httpclient module

add_subdirectory(zip)
add_subdirectory(stream)
add_subdirectory(../cpp-cellframe/NodeInterface ${CMAKE_BINARY_DIR}/NodeInterface)
add_subdirectory(../cpp-cellframe/DapTypes ${CMAKE_BINARY_DIR}/DapTypes)
add_subdirectory(appservice)
add_subdirectory(Core)

# Set include directories
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/websocket
    ${CMAKE_CURRENT_SOURCE_DIR}/qrscanner
    ${CMAKE_CURRENT_SOURCE_DIR}/wallet
    ${CMAKE_CURRENT_SOURCE_DIR}/web3_api
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/stream
    ${CMAKE_CURRENT_SOURCE_DIR}/../cpp-cellframe/NodeInterface
    ${CMAKE_CURRENT_SOURCE_DIR}/../cpp-cellframe/DapTypes
    ${CMAKE_CURRENT_SOURCE_DIR}/../cpp-cellframe/httpclient
    ${CMAKE_CURRENT_SOURCE_DIR}/appservice
)

# Link Qt libraries
target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Quick
    Qt6::Qml
    Qt6::Svg
    Qt6::Network
    Qt6::Core5Compat
)

# Link component libraries
target_link_libraries(${PROJECT_NAME} PUBLIC
    dap-websocket  # Generic WebSocket module
    cellframe-ui-wallet
    cellframe-ui-web3-api
    cellframe-ui-stream
    cellframe-node-interface
    dap-types
    dap-ui-fs
    cellframe-ui-appservice
)

# Export include directories to parent scope
set(DAP_UI_SDK_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} PARENT_SCOPE)
