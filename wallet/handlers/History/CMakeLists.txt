project(dap-handlers-history)

find_package(Qt6 REQUIRED COMPONENTS Core)

file(GLOB SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/*.h)

add_library(${PROJECT_NAME} STATIC ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../TransactionQueue
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        dap-handlers-base
        dap-handlers-factory
    PRIVATE
        Qt6::Core
)







