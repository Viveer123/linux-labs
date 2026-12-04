add_library(t01_model STATIC model.c)
target_include_directories(t01_model PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
