cmake_minimum_required(VERSION 3.16)
project(LogAnalyzer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall)

add_executable(logger 
    src/main.cpp
    src/log_analyzer.cpp
)

target_include_directories(logger PRIVATE include)