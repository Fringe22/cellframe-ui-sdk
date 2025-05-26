cmake_minimum_required(VERSION 3.16)

find_package(Qt6 COMPONENTS Core Test Network Core5Compat REQUIRED)

set(CMAKE_BUILD_TYPE Debug)
add_compile_options(-g)

get_filename_component(PARENT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
get_filename_component(TEST_MODULE_NAME ${PARENT_DIR} NAME)

message(STATUS "Module name: ${TEST_MODULE_NAME}")

function(get_test_sources TEST_FILE TEST_SOURCES_OUT)
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    string(REGEX REPLACE "^test_" "" BASE_NAME ${TEST_NAME})
    
    # Find all source files in the test directory
    file(GLOB_RECURSE ALL_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/*.h
    )
    
    # Get the test directory path
    get_filename_component(TEST_DIR ${TEST_FILE} DIRECTORY)
    
    # Find all source files in the test directory
    file(GLOB_RECURSE DIR_SOURCES
        ${TEST_DIR}/*.cpp
        ${TEST_DIR}/*.h
    )
    
    # Combine all sources
    list(APPEND IMPL_SOURCES ${ALL_SOURCES} ${DIR_SOURCES})
    list(REMOVE_DUPLICATES IMPL_SOURCES)
    
    set(${TEST_SOURCES_OUT} ${IMPL_SOURCES} PARENT_SCOPE)
endfunction()

# Recursively find all test header files
file(GLOB_RECURSE TEST_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*/test_*.h)

message(STATUS "Looking for tests recursively in: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "Found test files: ${TEST_FILES}")

foreach(TEST_FILE ${TEST_FILES})
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    
    set(TARGET_NAME "${TEST_MODULE_NAME}_${TEST_NAME}")
    message(STATUS "Creating target: ${TARGET_NAME} from file ${TEST_FILE}")
    
    # Check if target already exists
    if(NOT TARGET ${TARGET_NAME})
        get_test_sources(${TEST_FILE} TEST_SOURCES)
        
        message(STATUS "Test sources: ${TEST_SOURCES}")
        
        add_executable(${TARGET_NAME} ${TEST_SOURCES})
        
        target_link_libraries(${TARGET_NAME}
            PRIVATE
            Qt6::Core
            Qt6::Test
            Qt6::Network
            Qt6::Core5Compat
            dap_test_base
            dap-wallet-${TEST_MODULE_NAME}
            cellframe-sdk
            cellframe-ui-types
            dap-wallet-sdk-interface
            cellframe-ui-cellframenode
        )
        
        # Get the test directory path relative to the current source directory
        get_filename_component(TEST_DIR ${TEST_FILE} DIRECTORY)
        
        target_include_directories(${TARGET_NAME}
            PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${TEST_DIR}
            ${CMAKE_SOURCE_DIR}
            ../../${TEST_MODULE_NAME}
            ../../Test
        )
        
        set_target_properties(${TARGET_NAME} PROPERTIES
            AUTOMOC ON
            CXX_STANDARD 17
            CXX_STANDARD_REQUIRED ON
        )
        
        add_test(NAME "${TEST_MODULE_NAME}.${TEST_NAME}" COMMAND ${TARGET_NAME})
    else()
        message(STATUS "Target ${TARGET_NAME} already exists, skipping...")
    endif()
endforeach()
