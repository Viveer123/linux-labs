add_library(t01_controller STATIC controller.c)
target_include_directories(t01_controller PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(t01_controller PUBLIC t01_model t01_view)
