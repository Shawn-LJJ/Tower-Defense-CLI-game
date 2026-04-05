cmake_minimum_required(VERSION 3.28)
project(HelloWorld)

set(CMAKE_CXX_STANDARD 23)

include_directories(include)

add_executable(MyApp)

target_sources(MyApp
    PRIVATE
        src/main.cpp
        src/menu.cpp
        src/gameloop.cpp
        src/changeSetting.cpp
        src/drawMap.cpp
        src/session.cpp
        src/entityList.cpp
        src/logic.cpp
)   