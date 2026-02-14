cmake_minimum_required(VERSION 4.2.0)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(clox LANGUAGES C VERSION 0.0.0)
add_subdirectory(Src)
add_subdirectory(Deps)
