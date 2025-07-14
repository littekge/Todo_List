cmake_minimum_required(VERSION 3.15...4.0)
project(TodoList VERSION 0.4 DESCRIPTION "Todo list project" LANGUAGES CXX C)
add_executable(App app.cpp functions.cpp List.cpp Task.cpp machine_windows.cpp)

