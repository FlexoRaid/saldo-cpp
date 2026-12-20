cmake_minimum_required(VERSION 3.21)
project(saldo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets WebEngineWidgets WebChannel)

qt_add_executable(saldo
    src/main.cpp
    resources.qrc
)

target_link_libraries(saldo PRIVATE
    Qt6::Widgets
    Qt6::WebEngineWidgets
    Qt6::WebChannel
)

install(TARGETS saldo RUNTIME DESTINATION bin)