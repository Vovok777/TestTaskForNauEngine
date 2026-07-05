cmake_minimum_required(VERSION 3.8)
project(TestTask)

# Политики для MSVC
if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

# --- Подключаем FetchContent для скачивания библиотек ---
include(FetchContent)

# Lua

# sol2


# vectormath
FetchContent_Declare(
    vectormath
    GIT_REPOSITORY https://github.com/glampert/vectormath.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(vectormath)
if(NOT vectormath_POPULATED)
    FetchContent_Populate(vectormath)
    add_library(vectormath INTERFACE)
    target_include_directories(vectormath INTERFACE "${vectormath_SOURCE_DIR}")
    target_compile_features(vectormath INTERFACE cxx_std_11)
endif()

# Находим все .cpp файлы
file(GLOB_RECURSE SOURCES "*.cpp")

# Исключаем все, что в папке build
list(FILTER SOURCES EXCLUDE REGEX ".*build/.*")

# Исключаем все, что в папке _deps (зависимости)
list(FILTER SOURCES EXCLUDE REGEX ".*_deps/.*")

# Также исключаем все, что начинается с TestTask (если есть дубли)
# list(FILTER SOURCES EXCLUDE REGEX ".*TestTask.*\\.cpp")

# Находим .h файлы
file(GLOB_RECURSE HEADERS "*.h")
list(FILTER HEADERS EXCLUDE REGEX ".*build/.*")
list(FILTER HEADERS EXCLUDE REGEX ".*_deps/.*")

# Создаём исполняемый файл
add_executable(TestTask ${SOURCES} ${HEADERS})

# --- Пути для поиска заголовков ---
# Автоматически добавляем ВСЕ папки, где есть .h файлы
target_include_directories(TestTask
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${vectormath_SOURCE_DIR}
)

# --- Стандарт C++ ---
set_target_properties(TestTask PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

# --- Линковка библиотек ---
target_link_libraries(TestTask
    PRIVATE
        vectormath
)