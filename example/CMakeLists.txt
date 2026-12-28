cmake_minimum_required(VERSION 3.16)
project(first_triangle LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

add_executable(triangle main.cpp)
target_compile_features(triangle PRIVATE cxx_std_17)
target_link_libraries(triangle PRIVATE glfw OpenGL::GL)

install(TARGETS triangle RUNTIME DESTINATION bin)
