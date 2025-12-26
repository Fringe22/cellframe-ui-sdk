# Integration tests CMakeLists.txt for Transaction Composers

file(GLOB INTEGRATION_TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp")

# Include base test classes
set(BASE_TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/base/DapComposerBaseTest.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/base/DapComposerBaseTest.h
)

foreach(test_src ${INTEGRATION_TEST_SOURCES})
    get_filename_component(test_name ${test_src} NAME_WE)
    set(test_target "tx_composers_${test_name}")
    
    add_executable(${test_target} 
        ${test_src}
        ${BASE_TEST_SOURCES}
    )
    
    target_link_libraries(${test_target} PRIVATE
        Qt6::Core
        Qt6::Test
        Qt6::Network
        Qt6::Core5Compat
        dap-wallet-handlers
        cellframe-ui-appservice
        dap_compose
        dap_test_base
        cellframe-sdk
        sdk-interface
    )
    
    target_include_directories(${test_target} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/base
        ${CMAKE_CURRENT_SOURCE_DIR}/../..
        ${CMAKE_CURRENT_SOURCE_DIR}/../../..
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../..
    )
    
    set_target_properties(${test_target} PROPERTIES
        AUTOMOC ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
    )
    
    add_test(NAME ${test_target} COMMAND ${test_target})
endforeach()


