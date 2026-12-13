cmake_minimum_required(VERSION 3.28)
add_executable(main main.c dvd.c)
target_include_directories(main PUBLIC ${PROJECT_SOURCE_DIR}/include ${PROJECT_SOURCE_DIR}/vendored/stb)
target_link_libraries(main PRIVATE SDL3::SDL3)