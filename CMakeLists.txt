cmake_minimum_required(VERSION 4.0)
set(PROJECT_NAME SFML_Pong)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML COMPONENTS Graphics Audio Window System Network REQUIRED)

add_executable(${PROJECT_NAME}
                src/LIBS.h
                src/main.cpp
                src/Game.cpp
                src/Game.h
                src/Player.cpp
                src/Player.h
                src/Window.cpp
                src/Window.h
                src/Ball.cpp
                src/Ball.h
)
target_link_libraries(${PROJECT_NAME} SFML::Graphics SFML::Audio SFML::Window SFML::System SFML::Network)
file(COPY ${CMAKE_SOURCE_DIR}/res/
        DESTINATION ${CMAKE_BINARY_DIR}/res/)
