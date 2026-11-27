cmake_minimum_required(VERSION 3.16)
project(lab8_db LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(lab8_db
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(lab8_db PRIVATE Qt6::Widgets Qt6::Sql)
