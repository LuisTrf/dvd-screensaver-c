cmake_minimum_required(VERSION 3.28)

find_package(SDL3 REQUIRED)

add_executable(main main.c)
target_include_directories(main PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(main SDL3::SDL3)