cmake_minimum_required(VERSION 3.16)
project(Lab4 C)

set(CMAKE_C_STANDARD 11)
add_compile_options(-Wall -Wextra)
# оба исполняемых файла складываем в build/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Рекурсивно подключаем проекты заданий 1 и 2 (исходники лежат рядом, в Task01/Task02)
add_subdirectory(../Task01 task01)
add_subdirectory(../Task02 task02)
