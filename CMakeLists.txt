cmake_minimum_required(VERSION 3.16)
project(Restorano_mini_apskaitos_sistema LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Restorano_mini_apskaitos_sistema main.cpp)
configure_file(menu.txt menu.txt COPYONLY)
