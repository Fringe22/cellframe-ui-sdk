project(dap-handlers-factory)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} STATIC
    DapWorkerFactory.cpp
    DapWorkerFactory.h
    DapTaskRunner.cpp
    DapTaskRunner.h
    # DapCommandRegistrar excluded - it includes ALL commands, use custom registrar instead
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Core
    dap-handlers-base
)
