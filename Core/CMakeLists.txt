project(dap-core)

# Find Qt6 for standalone builds
find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} STATIC)

file(GLOB_RECURSE SOURCES
    DapLogger.cpp
    DapLogHandler.cpp
)

file(GLOB_RECURSE HEADERS
    DapLogger.h
    DapLogHandler.h
)

target_sources(${PROJECT_NAME} PRIVATE ${SOURCES} ${HEADERS})

# Set REPO_ROOT for include paths
get_filename_component(REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)

target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${REPO_ROOT}/cellframe-sdk/dap-sdk/core/include
    ${REPO_ROOT}/cellframe-sdk/dap-sdk/3rdparty/uthash/src
)

# Add win32-specific includes for registry.h
if(WIN32)
    target_include_directories(${PROJECT_NAME} PUBLIC 
        ${REPO_ROOT}/cellframe-sdk/dap-sdk/core/src/win32
    )
endif()

# Define DAP_BRAND and DAP_VERSION (fallback if not defined by parent)
if(NOT DEFINED BRAND)
  set(BRAND "Brand" CACHE STRING "Brand name")
endif()
if(NOT DEFINED VERSION_MAJOR)
  set(VERSION_MAJOR "1")
  set(VERSION_MINOR "0")
  set(VERSION_PATCH "0")
endif()

target_compile_definitions(${PROJECT_NAME} PRIVATE
    DAP_BRAND="${BRAND}"
    DAP_VERSION="${VERSION_MAJOR}.${VERSION_MINOR}-${VERSION_PATCH}"
)

# Link only Qt6::Core (no dap_crypto needed for DapLogger)
target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
)
