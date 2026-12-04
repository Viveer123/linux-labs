# Рекурсивная сборка Task02: подключаем подпроекты MVC
find_package(Threads REQUIRED)
add_subdirectory(model)
add_subdirectory(view)
add_subdirectory(controller)

add_executable(task02 task02.c)
target_link_libraries(task02 PRIVATE t02_controller t02_model t02_view Threads::Threads)
