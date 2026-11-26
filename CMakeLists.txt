cmake_minimum_required(VERSION 3.24)
project(MyGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

add_subdirectory(thirdparty/SDL)

add_executable(MyGame WIN32
    src/main.cpp
    src/game.cpp
    src/player.cpp
    src/double_pendulum.cpp
)
target_link_libraries(MyGame PRIVATE SDL3::SDL3)

if(MINGW)
    target_link_options(MyGame PRIVATE -static -static-libgcc -static-libstdc++)
elseif(UNIX AND NOT APPLE)
    target_link_options(MyGame PRIVATE -static-libgcc -static-libstdc++)
endif()
