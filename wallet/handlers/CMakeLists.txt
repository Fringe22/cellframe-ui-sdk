project(dap-wallet-handlers)

# Use the same Qt that was found by the root CMakeLists.txt
find_package(Qt6 COMPONENTS Core Gui Network Core5Compat Test REQUIRED)

add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE SOURCES
    *.cpp
)

file(GLOB_RECURSE HEADERS
    *.h
)

# Exclude test files from main library
list(FILTER SOURCES EXCLUDE REGEX "Test/.*")
list(FILTER HEADERS EXCLUDE REGEX "Test/.*")

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${Qt6Core_INCLUDE_DIRS}
    ${Qt6Test_INCLUDE_DIRS}
) 

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Core5Compat
    Qt6::Test
    dap_core
    dap_crypto
    cellframe-ui-cellframenode
    cellframe-ui-types
    cellframe-ui-appservice
    dap_compose
) 

# Enable testing
enable_testing()

# Add tests
add_subdirectory(Test) 