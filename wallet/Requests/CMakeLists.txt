cmake_minimum_required(VERSION 3.16)
project(dap-wallet-requests)

# Находим все необходимые компоненты Qt6
find_package(Qt6 COMPONENTS Core Gui Network Core5Compat Test REQUIRED)

# Создаем библиотеку
add_library(${PROJECT_NAME} STATIC)

# Автоматически находим все исходные файлы
file(GLOB_RECURSE ALL_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Response/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/RequestValidator/*.cpp
)

file(GLOB_RECURSE ALL_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/Response/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/RequestValidator/*.h
)

# Исключаем файлы тестов из основной библиотеки
list(FILTER ALL_SOURCES EXCLUDE REGEX "Test/.*")
list(FILTER ALL_HEADERS EXCLUDE REGEX "Test/.*")

target_sources(${PROJECT_NAME} 
    PRIVATE 
    ${ALL_SOURCES}
    ${ALL_HEADERS}
)

# Настраиваем пути для поиска заголовочных файлов
target_include_directories(${PROJECT_NAME} 
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

# Подключаем необходимые библиотеки
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Core5Compat
    Qt6::Test
    dap_core
    dap_crypto
    cellframe-ui-cellframenode
    cellframe-ui-types
    cellframe-ui-appservice
    dap_compose
)

# Настраиваем свойства проекта
set_target_properties(${PROJECT_NAME} PROPERTIES
    AUTOMOC ON
    AUTORCC ON
    AUTOUIC ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Включаем тестирование
enable_testing()

# Добавляем тесты
add_subdirectory(Test) 