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
        app/main.cpp
        app/SystemController.cpp
        human/Person.cpp
        human/DigitalHuman.cpp
        chat/ChatBot.cpp
        command/CommandRecognizer.cpp
        services/WeatherService.cpp
        services/MusicPlayer.cpp
        services/Calculator.cpp
        storage/FileManager.cpp
)

target_include_directories(digital_human_assistant PRIVATE
        app
        human
        chat
        command
        services
        storage
        lib
)
