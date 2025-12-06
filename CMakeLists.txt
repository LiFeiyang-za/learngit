cmake_minimum_required(VERSION 3.16)
project(MusicPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# --------------- Qt6 查找 ---------------
if(NOT CMAKE_PREFIX_PATH)
    set(CMAKE_PREFIX_PATH "D:/Qt/6.8.3/msvc2022_64" CACHE PATH "" FORCE)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Multimedia)

# --------------- 源码 ---------------
file(GLOB_RECURSE SRCS
     ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
     ${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp)
qt6_add_resources(RCC resources.qrc src/resources.qrc)

# --------------- 可执行文件 ---------------
add_executable(MusicPlayer main.cpp ${SRCS} ${RCC})
target_link_libraries(MusicPlayer Qt6::Core Qt6::Widgets Qt6::Multimedia)

# --------------- 中文不乱码 ---------------
if(MSVC)
    target_compile_options(MusicPlayer PRIVATE /utf-8)
endif()

# 关键：利用 Qt 自带的 windeployqt
add_custom_command(TARGET MusicPlayer POST_BUILD
    COMMAND ${Qt6_DIR}/../../../bin/windeployqt
            --no-translations
            --no-system-d3d-compiler
            --no-opengl-sw
            $<TARGET_FILE:MusicPlayer>
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running windeployqt ..."
)