cmake_minimum_required(VERSION 3.14)
project(TestTask)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    vectormath
    GIT_REPOSITORY https://github.com/glampert/vectormath.git
    GIT_TAG origin/master
)

FetchContent_MakeAvailable(vectormath)


add_executable(${PROJECT_NAME} TestTask.cpp)


target_include_directories(${PROJECT_NAME} PRIVATE 
    ${vectormath_SOURCE_DIR}
)