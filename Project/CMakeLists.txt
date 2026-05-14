cmake_minimum_required(VERSION 3.14)
project(GymTrainer LANGUAGES CXX)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
 
add_executable(gym_trainer
    main.cpp
    input.cpp
    program.cpp
)
 
target_compile_options(gym_trainer PRIVATE -Wall -Wextra -Wpedantic)
