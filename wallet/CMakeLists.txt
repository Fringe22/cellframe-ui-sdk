project(cellframe-ui-wallet)
add_library(${PROJECT_NAME} STATIC)

# Add subdirectories
add_subdirectory(Helpers)
add_subdirectory(handlers)
add_subdirectory(Requests)
add_subdirectory(TransactionQueue)
add_subdirectory(NotifyController)
add_subdirectory(serviceClient)
add_subdirectory(SDKInterface)
add_subdirectory(DapConfigManager)
add_subdirectory(autocomplete)
add_subdirectory(TransactionAssistent)
add_subdirectory(DataManager)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    Qt6::Network

    dap-ui-fs
    cellframe-ui-cellframenode
    cellframe-ui-types
    cellframe-ui-appservice
    dap_compose

    # Add all submodules
    dap-wallet-helpers
    dap-wallet-handlers
    dap-wallet-requests
    dap-wallet-transaction-queue
    dap-wallet-notify-controller
    dap-wallet-service-client
    dap-wallet-sdk-interface
    dap-wallet-config-manager
    dap-wallet-autocomplete
    dap-wallet-transaction-assistent
    dap-wallet-data-manager
)
