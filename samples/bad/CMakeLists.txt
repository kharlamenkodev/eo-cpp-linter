cmake_minimum_required(VERSION 3.20)
project(EoBadSample LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(eo_bad_sample bad.cpp)
