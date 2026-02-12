cmake_minimum_required(VERSION 3.16)

project(interfata VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Quick
    QuickControls2
    Positioning
    Location
    Network
)

qt_standard_project_setup()

qt_add_executable(appinterfata
    main.cpp
    NetworkManager.cpp
    NetworkManager.h
)

qt_add_qml_module(appinterfata
    URI interfata
    VERSION 1.0
    QML_FILES
        Main.qml
        SOURCES
        SOURCES
)

target_link_libraries(appinterfata
    PRIVATE
        Qt6::Quick
        Qt6::QuickControls2
        Qt6::Positioning
        Qt6::Location
        Qt6::Network
)

