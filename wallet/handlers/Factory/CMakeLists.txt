project(dap-handlers-factory)

add_library(${PROJECT_NAME} STATIC
    DapWorkerFactory.cpp
    DapWorkerFactory.h
    DapTaskRunner.cpp
    DapTaskRunner.h
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    dap-handlers-base
    dap-log-cpp
    dap-json-cpp
)







