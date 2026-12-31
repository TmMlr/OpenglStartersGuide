cmake_minimum_required(VERSION 3.16)
project(first_triangle LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(triangle main.cpp)
target_compile_features(triangle PRIVATE cxx_std_17)
target_link_libraries(triangle PRIVATE glfw OpenGL::GL)

install(TARGETS triangle RUNTIME DESTINATION bin)

add_executable(triangle-raii
    raii/main.cpp
    raii/camera.cpp
    raii/window.cpp
    raii/shader_program.cpp
    raii/mesh.cpp
    raii/texture.cpp
    raii/spaces.cpp
)
target_compile_features(triangle-raii PRIVATE cxx_std_17)
target_compile_definitions(triangle-raii PRIVATE GL_GLEXT_PROTOTYPES)
target_link_libraries(triangle-raii PRIVATE glfw OpenGL::GL glm::glm)
install(TARGETS triangle-raii RUNTIME DESTINATION bin)
