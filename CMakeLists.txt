cmake_minimum_required(VERSION 3.20)
project(bedrock_client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(bedrock_client SHARED
    src/dllmain.cpp
    src/input_state.cpp
    src/autoclicker.cpp)

target_compile_definitions(bedrock_client PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(bedrock_client PRIVATE user32 psapi)
target_compile_options(bedrock_client PRIVATE /W4 /permissive-)
