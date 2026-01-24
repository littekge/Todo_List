cmake_minimum_required(VERSION 3.15...4.0)
project(TodoList VERSION 0.6 DESCRIPTION "Todo list project" LANGUAGES CXX C)

# --- Set the C++ standard properly ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Find threads (adds -pthread automatically on MinGW) ---
find_package(Threads REQUIRED)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static -static-libgcc -static-libstdc++")
add_executable(app)
target_sources(app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app.cpp"
    # "${CMAKE_CURRENT_SOURCE_DIR}/src/displayManager.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/dynamic.cpp"
)
target_include_directories(app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# adding CLI library
add_subdirectory(lib/CLI)
target_link_libraries(app PRIVATE CLIlib)

# fetching ftxui lib
    include(FetchContent)
    FetchContent_Declare(ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
    GIT_TAG v6.1.9
    )
    FetchContent_MakeAvailable(ftxui)

    target_link_libraries(app PRIVATE
        # Chose a submodule
        ftxui::component
        ftxui::dom
        ftxui::screen
    )

# fetching boost lib
    set(BOOST_INCLUDE_LIBRARIES serialization filesystem)
    set(BOOST_ENABLE_CMAKE ON)
    FetchContent_Declare(boost 
    GIT_REPOSITORY https://github.com/boostorg/boost
    GIT_TAG boost-1.89.0
    )
    FetchContent_MakeAvailable(boost)

    target_link_libraries(app PRIVATE
        Boost::serialization
        Boost::filesystem
    )

# setting output directory
set_target_properties(
    app
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}../exec
)