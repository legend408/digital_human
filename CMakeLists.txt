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

add_executable(digital_human_assistant
        1/main.cpp
        1/SystemController.cpp
        2/Person.cpp
        2/DigitalHuman.cpp
        3.1/ChatBot.cpp
        4.1/CommandRecognizer.cpp
        5.1/WeatherService.cpp
        5.1/MusicPlayer.cpp
        5.1/Calculator.cpp
        6/FileManager.cpp
)

target_include_directories(digital_human_assistant PRIVATE
        1
        2
        3.1
        4.1
        5.1
        6
)
