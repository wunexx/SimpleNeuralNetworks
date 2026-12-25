cmake_minimum_required(VERSION 3.20)
project(snn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(engine src/Network.cpp src/Training.cpp src/Helper.cpp)
target_include_directories(engine PUBLIC src)

add_executable(image apps/image/main.cpp apps/image/Image.cpp)
target_link_libraries(image engine)
