cmake_minimum_required(VERSION 3.16)
project(StudentGradeSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(grade_system
    src/main.cpp
    src/Subject.cpp
    src/Grade.cpp
    src/Student.cpp
    src/StudentGroup.cpp
)