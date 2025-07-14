cmake_minimum_required(VERSION 3.15...4.0)
project(TodoList VERSION 0.4 DESCRIPTION "Todo list project" LANGUAGES CXX C)

if(MINGW)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static -static-libgcc -static-libstdc++")
    add_executable(app app.cpp functions.cpp List.cpp Task.cpp machine_windows.cpp)
else()
    add_executable(app app.cpp functions.cpp List.cpp Task.cpp machine_linux.cpp)
endif()
set_target_properties(
    app
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}../exec
)
