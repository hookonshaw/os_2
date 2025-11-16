cmake_minimum_required(VERSION 3.10)
project(OSLAB_2)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройка компилятора
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -Wall -Wextra")

# Основная программа (правильный путь к файлу)
add_executable(kmeans src/main.cpp)
target_link_libraries(kmeans pthread)

# Устанавлием выходной каталог
set_target_properties(kmeans PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)