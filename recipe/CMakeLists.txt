cmake_minimum_required(VERSION 3.15)
project(libkml_consumer LANGUAGES CXX)

find_package(LibKML CONFIG REQUIRED)

add_executable(libkml_consumer test_libkml.cpp)
target_include_directories(libkml_consumer PRIVATE "$ENV{LIBRARY_INC}")
target_link_libraries(libkml_consumer PRIVATE kmlengine)
