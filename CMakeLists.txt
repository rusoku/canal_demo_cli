cmake_minimum_required(VERSION 3.28)
project(canal_demo_cli)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_GENERATOR_PLATFORM x64)

add_executable(canal_demo_cli
        canal.h
        main.cpp
)

target_link_directories(canal_demo_cli PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(canal_demo_cli
        canal
)

#set_property(TARGET canal_demo_cli PROPERTY
#     MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
