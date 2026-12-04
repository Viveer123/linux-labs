# Рекурсивная сборка Task01: подключаем подпроекты MVC
add_subdirectory(model)
add_subdirectory(view)
add_subdirectory(controller)

add_executable(task01 task01.c)
target_link_libraries(task01 PRIVATE t01_controller t01_model t01_view)
