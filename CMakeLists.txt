cmake_minimum_required(VERSION 3.10)
project(SnakeGame CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 CONFIG REQUIRED)
add_executable(snake src/main.cpp src/Game.cpp src/Snake.cpp)
target_link_libraries(snake PRIVATE $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main> SDL2::SDL2)
