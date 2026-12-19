cmake_minimum_required(VERSION 3.16)
project(oop_game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(game
        main.cpp
        model/Lemming.cpp
        model/Walker.cpp
        model/Model.cpp
        view/View.cpp
        model/Trigger.cpp
        model/Digger.cpp
        model/Climber.cpp
        controller/Controller.cpp
        levels/LevelLoader.cpp
)


if(MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -static")
endif()
file(COPY levels/ DESTINATION ${CMAKE_BINARY_DIR})