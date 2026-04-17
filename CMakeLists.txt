cmake_minimum_required(VERSION 3.20)
project(DesktopIconOverlay LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR "DIO targets Windows only.")
endif()

include(FetchContent)
FetchContent_Declare(nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(nlohmann_json)

add_executable(dio WIN32
    src/main.cpp
    src/App.cpp
    src/DesktopWindow.cpp
    src/DesktopShell.cpp
    src/IconScanner.cpp
    src/IconCache.cpp
    src/Layout.cpp
    src/RuleEngine.cpp
    src/Storage.cpp
    src/Watcher.cpp
)

target_include_directories(dio PRIVATE src)

target_link_libraries(dio PRIVATE
    nlohmann_json::nlohmann_json
    d2d1 dwrite windowscodecs
    shell32 shlwapi ole32 uuid
    user32 gdi32
)

target_compile_definitions(dio PRIVATE
    UNICODE _UNICODE
    NOMINMAX WIN32_LEAN_AND_MEAN)

if(MSVC)
    target_compile_options(dio PRIVATE /W4 /permissive- /utf-8)
    set_property(TARGET dio PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    target_link_options(dio PRIVATE $<$<CONFIG:Release>:/LTCG>)
    set_target_properties(dio PROPERTIES INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
endif()
