cmake_minimum_required(VERSION 3.16)
project(DinoRunner CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.0.0 
)
FetchContent_MakeAvailable(SFML)

add_executable(DinoRunner 
    main.cpp
    src/Game.cpp
    src/Dinosaur.cpp
    src/Ground.cpp
    src/Obstacle.cpp
    src/Coins.cpp
    src/ScoreManager.cpp
    src/InputHandler.cpp
    src/CollisionDetector.cpp
)

target_include_directories(DinoRunner PRIVATE include)

target_link_libraries(DinoRunner PRIVATE
    SFML::Graphics
    SFML::Audio
)