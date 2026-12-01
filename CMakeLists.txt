cmake_minimum_required(VERSION 3.10)
project(watermark CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(watermark main.cpp bmp.cpp watermark.cpp)
target_compile_options(watermark PRIVATE -Wall -Wextra)