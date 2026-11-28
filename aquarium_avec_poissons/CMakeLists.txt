cmake_minimum_required(VERSION 3.5)

project(aquarium_avec_poissons LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(aquarium_avec_poissons main.cpp
    aquarium.cpp
    aquarium.h
    poisson.cpp
    poisson.h
    camera.cpp
    camera.h
    shader.h
    shader.cpp
    renderer.cpp
    renderer.h
    vertexbuffer.cpp
    vertexbuffer.h
    vertexarray.h
    vertextarray.cpp
    object.h
    object.cpp
    texture.cpp
    texture.h
    stb_images/stb_images.cpp
    stb_images/stb_images.h
    uvbuffer.h
    uvbuffer.cpp
    navigationcontrols.cpp
    navigationcontrols.h
    controls.h
    controls.cpp)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)

target_link_libraries(aquarium_avec_poissons
    PRIVATE
        OpenGL::GL
        GLEW::GLEW
        glfw
)

include(GNUInstallDirs)
install(TARGETS aquarium_avec_poissons
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
