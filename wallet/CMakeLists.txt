project(cellframe-ui-wallet)
add_library(${PROJECT_NAME} STATIC)


# Add all subdirectories first (without tests)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Helpers")
    add_subdirectory(Helpers)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/handlers")
    add_subdirectory(handlers)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/models")
    add_subdirectory(models)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Requests")
    add_subdirectory(Requests)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/TransactionQueue")
    add_subdirectory(TransactionQueue)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/NotifyController")
    add_subdirectory(NotifyController)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/serviceClient")
    add_subdirectory(serviceClient)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SDKInterface")
    add_subdirectory(SDKInterface)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/DapConfigManager")
    add_subdirectory(DapConfigManager)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/autocomplete")
    add_subdirectory(autocomplete)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/TransactionAssistent")
    add_subdirectory(TransactionAssistent)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/DataManager")
    add_subdirectory(DataManager)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/TransactionModule")
    add_subdirectory(TransactionModule)
endif()

if(NOT IOS)
    # Then add test directories based on TEST_GROUPS
    if(WALLET_TEST_ENABLED)
        message(STATUS "Adding wallet test directories...")
        message(STATUS "Selected test groups: ${TEST_GROUPS}")

        # Add base test library first
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Test")
            message(STATUS "Adding base test directory")
            add_subdirectory(Test Test_build)
        endif()

        # Then add module-specific tests based on TEST_GROUPS
        if("${TEST_GROUPS}" STREQUAL "all")
            set(ENABLE_HELPERS ON)
            set(ENABLE_HANDLERS ON)
            set(ENABLE_REQUESTS ON)
            set(ENABLE_SDKINTERFACE ON)
        set(ENABLE_MODELS ON)
        else()
            string(FIND "${TEST_GROUPS}" "Helpers" HELPERS_FOUND)
            string(FIND "${TEST_GROUPS}" "handlers" HANDLERS_FOUND)
            string(FIND "${TEST_GROUPS}" "Requests" REQUESTS_FOUND)
            string(FIND "${TEST_GROUPS}" "SDKInterface" SDKINTERFACE_FOUND)
        string(FIND "${TEST_GROUPS}" "models" MODELS_FOUND)

            if(NOT ${HELPERS_FOUND} EQUAL -1)
                set(ENABLE_HELPERS ON)
            endif()
            if(NOT ${HANDLERS_FOUND} EQUAL -1)
                set(ENABLE_HANDLERS ON)
            endif()
            if(NOT ${REQUESTS_FOUND} EQUAL -1)
                set(ENABLE_REQUESTS ON)
            endif()
            if(NOT ${SDKINTERFACE_FOUND} EQUAL -1)
                set(ENABLE_SDKINTERFACE ON)
            endif()
            if(NOT ${MODELS_FOUND} EQUAL -1)
                set(ENABLE_MODELS ON)
            endif()
        endif()

        if(ENABLE_HELPERS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Helpers/Test")
            message(STATUS "Adding Helpers tests")
            add_subdirectory(Helpers/Test Helpers_Test_build)
        endif()

        if(ENABLE_HANDLERS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/handlers/Test")
            message(STATUS "Adding handlers tests")
            add_subdirectory(handlers/Test handlers_Test_build)
        endif()

        if(ENABLE_REQUESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Requests/Test")
            message(STATUS "Adding Requests tests")
            add_subdirectory(Requests/Test Requests_Test_build)
        endif()

        if(ENABLE_SDKINTERFACE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SDKInterface/Test")
            message(STATUS "Adding SDKInterface tests")
            add_subdirectory(SDKInterface/Test SDKInterface_Test_build)
        endif()
        
        # TransactionModule tests - always enabled with wallet tests
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/TransactionModule/Test")
            message(STATUS "Adding TransactionModule tests")
            add_subdirectory(TransactionModule/Test TransactionModule_Test_build)
        endif()
    endif()
    
    if(ENABLE_MODELS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/models/Test")
        message(STATUS "Adding models tests")
        add_subdirectory(models/Test models_Test_build)
    endif()
endif()

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../cpp-cellframe/NodeInterface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../cpp-cellframe/SDKInterface
    ${CMAKE_CURRENT_SOURCE_DIR}/../../cpp-cellframe/DapTypes
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    Qt6::Network

    dap-ui-fs
    cellframe-node-interface
    dap-types
    sdk-interface
    cellframe-ui-appservice
    dap_compose

    # Add all submodules
    dap-wallet-helpers
    dap-wallet-handlers
    dap-wallet-models
    dap-wallet-requests
    dap-wallet-transaction-queue
    dap-wallet-notify-controller
    dap-wallet-service-client
    dap-wallet-config-manager
    dap-wallet-autocomplete
    dap-wallet-transaction-assistent
    dap-wallet-data-manager
    dap-wallet-transaction-module
)
