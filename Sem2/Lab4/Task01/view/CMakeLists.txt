add_library(t01_view STATIC view.c)
target_include_directories(t01_view PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(t01_view PUBLIC t01_model)
