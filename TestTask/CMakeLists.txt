cmake_minimum_required(VERSION 3.8)
project(TestTask)

if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,\
$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,\
$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

include(FetchContent)

# vectormath

FetchContent_Declare(
    vectormath
    GIT_REPOSITORY https://github.com/glampert/vectormath.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(vectormath)

add_library(vectormath INTERFACE)
target_include_directories(vectormath INTERFACE "${vectormath_SOURCE_DIR}")

# Lua

FetchContent_Declare(
    lua
    GIT_REPOSITORY https://github.com/walterschell/Lua.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(lua)

# sol2

FetchContent_Declare(
    sol2
    GIT_REPOSITORY https://github.com/ThePhD/sol2.git
    GIT_TAG v3.3.1
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(sol2)

# Sources

file(GLOB_RECURSE SOURCES "*.cpp")
list(FILTER SOURCES EXCLUDE REGEX ".*/build/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/_deps/.*")

file(GLOB_RECURSE HEADERS "*.h")
list(FILTER HEADERS EXCLUDE REGEX ".*/build/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*/_deps/.*")

# Executable

add_executable(TestTask
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(TestTask
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TestTask PRIVATE cxx_std_20)

target_link_libraries(TestTask
    PRIVATE
        vectormath
        lua_static
        sol2
)