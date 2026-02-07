cmake_minimum_required(VERSION 3.31)
project(NetoAsync)

set(CMAKE_CXX_STANDARD 23)

add_executable(NetoAsync
        firstTask/main.cpp
        #secondTask/main.cpp

        libio.cppm
)

target_sources(NetoAsync
        PUBLIC
        FILE_SET all_my_modules TYPE CXX_MODULES FILES
        libio.cppm
)