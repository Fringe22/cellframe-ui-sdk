# UIFormatters library
# UI markup formatters for transaction confirmation dialogs and queue list display

set(UIFORMATTERS_SOURCES
    IUIFormatter.cpp
    DapDefaultUIFormatter.cpp
    DapUIFormatterFactory.cpp
    # Transaction formatters
    DapTxCreateFormatter.cpp
    DapTxJsonFormatter.cpp
    # Conditional TX formatters
    DapTxCondFormatter.cpp
    DapTxCondRefillFormatter.cpp
    DapTxCondRemoveFormatter.cpp
    # Staking formatters
    DapTxStakeLockFormatter.cpp
    DapTxStakeTakeFormatter.cpp
    DapTxStakeDelegateFormatter.cpp
    DapTxStakeInvalidateFormatter.cpp
    DapTxOrderStakerFormatter.cpp
    # DEX formatters
    DapTxDexOrderCreateFormatter.cpp
    DapTxDexOrderRemoveFormatter.cpp
    DapTxDexPurchaseFormatter.cpp
    # Voting formatters
    DapTxVotingFormatter.cpp
    DapTxVoteFormatter.cpp
    # Shared funds formatters
    DapTxSharedHoldFormatter.cpp
    DapTxSharedRefillFormatter.cpp
    DapTxSharedSignFormatter.cpp
    DapTxSharedTakeFormatter.cpp
)

set(UIFORMATTERS_HEADERS
    IUIFormatter.h
    DapDefaultUIFormatter.h
    DapUIFormatterFactory.h
    DapTxCreateFormatter.h
    DapTxJsonFormatter.h
    DapTxCondFormatter.h
    DapTxCondRefillFormatter.h
    DapTxCondRemoveFormatter.h
    DapTxStakeLockFormatter.h
    DapTxStakeTakeFormatter.h
    DapTxStakeDelegateFormatter.h
    DapTxStakeInvalidateFormatter.h
    DapTxOrderStakerFormatter.h
    DapTxDexOrderCreateFormatter.h
    DapTxDexOrderRemoveFormatter.h
    DapTxDexPurchaseFormatter.h
    DapTxVotingFormatter.h
    DapTxVoteFormatter.h
    DapTxSharedHoldFormatter.h
    DapTxSharedRefillFormatter.h
    DapTxSharedSignFormatter.h
    DapTxSharedTakeFormatter.h
)

add_library(dap-ui-formatters STATIC
    ${UIFORMATTERS_SOURCES}
    ${UIFORMATTERS_HEADERS}
)

target_link_libraries(dap-ui-formatters
    PUBLIC
        Qt6::Core
        dap-wallet-helpers
        dap-handlers-base
        dap-types
)

target_include_directories(dap-ui-formatters
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
        ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/handlers
        ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/handlers/Core
)

