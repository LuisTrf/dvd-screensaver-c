cmake_minimum_required(VERSION 3.28)

project(project)

add_subdirectory(src)
file(COPY "${CMAKE_SOURCE_DIR}/resources" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
