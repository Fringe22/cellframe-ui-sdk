project(dap-wallet-requests)

find_package(Qt6 COMPONENTS Core Gui Network Core5Compat REQUIRED)

add_library(${PROJECT_NAME} STATIC)

file(GLOB MAIN_SOURCES
    *.cpp
)

file(GLOB MAIN_HEADERS
    *.h
)

file(GLOB_RECURSE RESPONSE_SOURCES
    Response/*.cpp
)

file(GLOB_RECURSE RESPONSE_HEADERS
    Response/*.h
)

file(GLOB_RECURSE VALIDATOR_SOURCES
    RequestValidator/*.cpp
)

file(GLOB_RECURSE VALIDATOR_HEADERS
    RequestValidator/*.h
)

set(SOURCES
    ${MAIN_SOURCES}
    ${RESPONSE_SOURCES}
    ${VALIDATOR_SOURCES}
)

set(HEADERS
    ${MAIN_HEADERS}
    ${RESPONSE_HEADERS}
    ${VALIDATOR_HEADERS}
)

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}) 

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Core5Compat
    dap_core
    dap_crypto
    cellframe-ui-cellframenode
    cellframe-ui-types
    cellframe-ui-appservice
    dap_compose
) 