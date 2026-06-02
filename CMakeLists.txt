cmake_minimum_required(VERSION 3.20)

project(DigitalHumanAssistant)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (WIN32)
    if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
    elseif (MSVC)
        add_compile_options(/source-charset:utf-8 /execution-charset:utf-8)
    endif ()
endif ()

# 最终整合版：对应课程设计里的“C++智能数字人助手”
# 运行这个目标时，程序入口是 1/main.cpp。
add_executable(digital_human_assistant
        1/main.cpp
        1/SystemController.cpp
        2/Person.cpp
        2/DigitalHuman.cpp
        3/ChatBot.cpp
        4/CommandRecognizer.cpp
        5/WeatherService.cpp
        5/MusicPlayer.cpp
        5/Calculator.cpp
        6/FileManager.cpp
)

target_include_directories(digital_human_assistant PRIVATE
        1
        2
        3
        4
        5
        6
)
