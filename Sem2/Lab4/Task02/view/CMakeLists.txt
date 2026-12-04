add_library(t02_view STATIC view.c)
target_include_directories(t02_view PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(t02_view PUBLIC t02_model)
