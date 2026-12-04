find_package(Threads REQUIRED)
add_library(t02_model STATIC model.c)
target_include_directories(t02_model PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(t02_model PUBLIC Threads::Threads)
