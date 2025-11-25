# Unit tests CMakeLists.txt

file(GLOB UNIT_TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp")

foreach(test_src ${UNIT_TEST_SOURCES})
    get_filename_component(test_name ${test_src} NAME_WE)
    set(test_target "transaction_queue_${test_name}")
    
    add_executable(${test_target} ${test_src})
    
    target_link_libraries(${test_target} PRIVATE
        Qt6::Core
        Qt6::Test
        Qt6::Network
        dap-wallet-transaction-queue
        cellframe-ui-appservice
    )
    
    target_include_directories(${test_target} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
        ${CMAKE_CURRENT_SOURCE_DIR}/../..
        ${CMAKE_CURRENT_SOURCE_DIR}/mocks
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../handlers
    )
    
    set_target_properties(${test_target} PROPERTIES
        AUTOMOC ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
    )
    
    add_test(NAME ${test_target} COMMAND ${test_target})
endforeach()
