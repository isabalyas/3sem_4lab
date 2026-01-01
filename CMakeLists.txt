cmake_minimum_required(VERSION 3.10)
project(3Sem_4Lab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -O2 -Wall -Wextra")

# ЗАДАНИЕ 1: Примитивы синхронизации (гонка потоков)
add_executable(task1_sync_race
    task1/main.cpp
    task1/prim_sync.cpp
    task1/race_tasks.cpp
)
target_include_directories(task1_sync_race PRIVATE task1)

# ЗАДАНИЕ 2: Поиск дат в диапазоне
add_executable(task2_date_search
    task2/main.cpp
    task2/datesearch.cpp
)
target_include_directories(task2_date_search PRIVATE task2)

# ЗАДАНИЕ 3: Алгоритм банкира
add_executable(task3_banker
    task3/main.cpp
    task3/banker.cpp
)
target_include_directories(task3_banker PRIVATE task3)

# Показать какие цели доступны
message(STATUS "=== Доступные исполняемые файлы ===")
message(STATUS "  task1_sync_race   - Задание 1: Гонка потоков с примитивами синхронизации")
message(STATUS "  task2_date_search - Задание 2: Поиск дат в диапазоне")
message(STATUS "  task3_banker      - Задание 3: Алгоритм банкира")