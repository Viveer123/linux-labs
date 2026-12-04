add_library(t02_controller STATIC controller.c)
target_include_directories(t02_controller PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(t02_controller PUBLIC t02_model t02_view)
