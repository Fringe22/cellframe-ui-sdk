# Qt-free core: headers/sources used by both Service and GUI
add_library(dap-wallet-helpers-core STATIC
    CommandKeys.cpp
    CommandKeys.h
    DapPathDefines.cpp
    DapPathDefines.h
    DapRequestTypes.h
    OperationContext.cpp
    OperationContext.h
)

target_include_directories(dap-wallet-helpers-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(dap-wallet-helpers-core
    PUBLIC
        dap-json-cpp
        dap-log-cpp
)

# Full helpers library with Qt (GUI only)
project(dap-wallet-helpers)

find_package(Qt6 COMPONENTS Core Gui Network Core5Compat REQUIRED)

add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE SOURCES *.cpp)
file(GLOB_RECURSE HEADERS *.h)

list(FILTER SOURCES EXCLUDE REGEX "Test/.*")
list(FILTER HEADERS EXCLUDE REGEX "Test/.*")
# Exclude files already in dap-wallet-helpers-core
list(FILTER SOURCES EXCLUDE REGEX "CommandKeys\\.cpp$")
list(FILTER SOURCES EXCLUDE REGEX "DapPathDefines\\.cpp$")
list(FILTER SOURCES EXCLUDE REGEX "OperationContext\\.cpp$")

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        dap-wallet-helpers-core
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
