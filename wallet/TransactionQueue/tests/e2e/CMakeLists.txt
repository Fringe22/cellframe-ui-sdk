# E2E tests CMakeLists.txt

file(GLOB E2E_TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp")

# DapCommandRegistrar and DapDictionaryCommand have cyclic deps and are not part
# of their respective handler libraries; compile them directly into each test
# executable (same approach as the main app).
set(COMMAND_REGISTRAR_EXTRA_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../handlers/Factory/DapCommandRegistrar.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../handlers/DapDictionaryCommand.cpp"
)

# Close --start-group at the very end of the link line (see integration/CMakeLists.txt for details).
set(CMAKE_CXX_STANDARD_LIBRARIES "${CMAKE_CXX_STANDARD_LIBRARIES} -Wl,--end-group")

foreach(test_src ${E2E_TEST_SOURCES})
    get_filename_component(test_name ${test_src} NAME_WE)
    set(test_target "transaction_queue_${test_name}")
    
    add_executable(${test_target} ${test_src} ${COMMAND_REGISTRAR_EXTRA_SRC})
    
    target_link_libraries(${test_target} PRIVATE
        Qt6::Core
        Qt6::Test
        Qt6::Network
        cellframe-ui-appservice
        dap-wallet-handlers
        dap-wallet-transaction-queue
        dap-wallet-data-manager
    )
    
    target_include_directories(${test_target} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/..
        ${CMAKE_CURRENT_SOURCE_DIR}/../..
        ${CMAKE_CURRENT_SOURCE_DIR}/../../../handlers
    )
    
    set_target_properties(${test_target} PROPERTIES
        AUTOMOC ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        LINK_FLAGS "-Wl,--start-group"
    )
    
    add_test(NAME ${test_target} COMMAND ${test_target})
endforeach()
