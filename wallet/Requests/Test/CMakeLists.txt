cmake_minimum_required(VERSION 3.16)

# Находим Qt компоненты
find_package(Qt6 COMPONENTS Core Test Network Core5Compat REQUIRED)

# Добавляем флаги для отладки
set(CMAKE_BUILD_TYPE Debug)
add_compile_options(-g)

# Функция для автоматического поиска и добавления тестов
function(get_test_sources TEST_FILE TEST_SOURCES_OUT)
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    string(REGEX REPLACE "^test_" "" BASE_NAME ${TEST_NAME})
    
    # Ищем все связанные исходные файлы
    file(GLOB IMPL_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/TestRequestValidator/${BASE_NAME}*.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/TestRequestValidator/${BASE_NAME}*.h
    )
    
    # Добавляем файл с реализацией теста, если он существует
    string(REGEX REPLACE ".h$" ".cpp" TEST_SOURCE ${TEST_FILE})
    if(EXISTS ${TEST_SOURCE})
        list(APPEND IMPL_SOURCES ${TEST_SOURCE})
    endif()
    
    list(APPEND IMPL_SOURCES ${TEST_FILE})
    list(REMOVE_DUPLICATES IMPL_SOURCES)
    
    set(${TEST_SOURCES_OUT} ${IMPL_SOURCES} PARENT_SCOPE)
endfunction()

# Сначала собираем базовый класс как библиотеку
add_library(dap_test_base STATIC
    DapBaseTestClass.cpp
    DapBaseTestClass.h
)

target_link_libraries(dap_test_base
    PRIVATE
    Qt6::Core
    Qt6::Test
    dap-wallet-requests
    dap-wallet-helpers
)

# Добавляем пути для поиска заголовочных файлов базового класса
target_include_directories(dap_test_base
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/Requests
    ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/Helpers
)

set_target_properties(dap_test_base PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Находим все тестовые файлы
file(GLOB TEST_FILES ${CMAKE_CURRENT_SOURCE_DIR}/TestRequestValidator/test_*.h)

# Для каждого тестового файла создаем исполняемый файл
foreach(TEST_FILE ${TEST_FILES})
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    
    get_test_sources(${TEST_FILE} TEST_SOURCES)
    
    # Создаем исполняемый файл теста
    add_executable(${TEST_NAME} ${TEST_SOURCES})
    
    # Подключаем необходимые библиотеки из основного проекта
    target_link_libraries(${TEST_NAME}
        PRIVATE
        Qt6::Core
        Qt6::Test
        Qt6::Network
        Qt6::Core5Compat
        dap_test_base
        dap-wallet-requests
        dap-wallet-helpers
        cellframe-ui-sdk
        cellframe-sdk
    )
    
    # Настраиваем пути для поиска заголовочных файлов
    target_include_directories(${TEST_NAME}
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/TestRequestValidator
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/Requests
        ${CMAKE_SOURCE_DIR}/cellframe-ui-sdk/wallet/Helpers
    )
    
    # Включаем поддержку Qt MOC
    set_target_properties(${TEST_NAME} PROPERTIES
        AUTOMOC ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
    )
    
    # Добавляем тест в систему CTest
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach() 