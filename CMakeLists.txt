cmake_minimum_required(VERSION 3.16)
project(my_player)
find_package(Qt5 REQUIRED COMPONENTS Widgets Multimedia)
set(CMAKE_AUTOMOC ON)

# Ensure source files (e.g. Chinese comments) are treated as UTF-8
if(MSVC)
	# MSVC: set source and execution charset to UTF-8
	add_compile_options("/source-charset:UTF-8" "/execution-charset:UTF-8")
else()
	# GCC/Clang: set input and execution charset to UTF-8
	add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()
add_executable(my_player
    src/main.cpp
    src/MainWindow.cpp src/MainWindow.h
    src/TimeUtils.cpp src/TimeUtils.h
    src/LyricLoader.cpp src/LyricLoader.h
    src/ThemeManager.cpp src/ThemeManager.h
    src/ShuffleEngine.cpp src/ShuffleEngine.h
)
target_link_libraries(my_player Qt5::Widgets Qt5::Multimedia)
