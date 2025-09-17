cmake_minimum_required(VERSION 3.5)

project(TestGraphics LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

set(SRC_FILES
	src/Main.cpp
)

add_executable(TestGraphics ${SRC_FILES})

