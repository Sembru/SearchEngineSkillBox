cmake_minimum_required(VERSION 4.2)

project(search_engine)

add_executable(search_engine_tests tests.cpp)

target_include_directories(search_engine_tests PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(search_engine_tests PRIVATE search_engine_lib)