cmake_minimum_required(VERSION 3.15)
project(AI_Code_Creator VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++ -mwindows")
elseif(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS UNICODE _UNICODE)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

add_executable(AI_Code_Creator WIN32
    src/main.cpp
    src/neural_network.cpp
    src/ai_engine.cpp
    src/code_generator.cpp
    src/resource.rc
)

if(WIN32)
    target_link_libraries(AI_Code_Creator PRIVATE user32 gdi32 comctl32 comdlg32 shell32 ole32)
endif()

add_executable(AI_Tests
    tests/test_ai.cpp
    src/neural_network.cpp
    src/ai_engine.cpp
    src/code_generator.cpp
)
