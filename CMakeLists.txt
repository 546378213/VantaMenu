cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(VantaMenu VERSION 1.0.0)

set(CMAKE_BUILD_TYPE Release)

# we need C for minhook and hde64 dumbass
enable_language(C)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

set(LOCAL_IMGUI_DIR "C:/Users/Usuario/Documents/Data/ImGui")
set(LOCAL_IMCOCOS_DIR "C:/Users/Usuario/Documents/Data/ImCocos")
set(LOCAL_MINHOOK_DIR "C:/Users/Usuario/Documents/Data/MinHook")

# add minhook and hde64 source files shit
list(APPEND SOURCES
    ${LOCAL_IMCOCOS_DIR}/src/backend.cpp
    ${LOCAL_IMCOCOS_DIR}/src/hooks.cpp
    ${LOCAL_IMGUI_DIR}/imgui.cpp
    ${LOCAL_IMGUI_DIR}/imgui_widgets.cpp
    ${LOCAL_IMGUI_DIR}/imgui_tables.cpp
    ${LOCAL_IMGUI_DIR}/imgui_draw.cpp
    ${LOCAL_IMGUI_DIR}/imgui_demo.cpp
    ${LOCAL_IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
    
    # minhook core files lol
    ${LOCAL_MINHOOK_DIR}/src/buffer.c
    ${LOCAL_MINHOOK_DIR}/src/hook.c
    ${LOCAL_MINHOOK_DIR}/src/trampoline.c
    
    # hde64 disassembler (THIS FIXES YOUR ERROR DUMBASS)
    ${LOCAL_MINHOOK_DIR}/src/hde/hde64.c
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK!")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

# include minhook and hde64 headers xd
target_include_directories(${PROJECT_NAME} PRIVATE
    ${LOCAL_IMCOCOS_DIR}/include
    ${LOCAL_IMGUI_DIR}
    ${LOCAL_MINHOOK_DIR}/include
    ${LOCAL_MINHOOK_DIR}/src/hde
)

target_link_libraries(${PROJECT_NAME} kernel32)

setup_geode_mod(${PROJECT_NAME})