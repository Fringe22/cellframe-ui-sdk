project(dap-wallet-helpers)

find_package(Qt6 COMPONENTS Core Gui Network Core5Compat REQUIRED)

add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE SOURCES
    *.cpp
)

file(GLOB_RECURSE HEADERS
    *.h
)

# Exclude test files from the main library
list(FILTER SOURCES EXCLUDE REGEX "Test/.*")
list(FILTER HEADERS EXCLUDE REGEX "Test/.*")

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}) 

target_link_libraries(${PROJECT_NAME}
    PUBLIC
    dap-json-cpp
    dap-log-cpp
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    Qt6::Network
    dap_core
    dap_crypto
    cellframe-node-interface
    dap-types
    dap_compose
)
