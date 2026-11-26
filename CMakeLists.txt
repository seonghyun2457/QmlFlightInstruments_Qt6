cmake_minimum_required(VERSION 3.16)

project(QmlFlightInstruments VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build the demo app (Source/Main.cpp) only when this project is built on its own.
# When it is added to another project with add_subdirectory(), the library is built and the parent project will provide main.cpp
if (CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(QMLFI_DEFAULT_BUILD_DEMO ON)
else()
    set(QMLFI_DEFAULT_BUILD_DEMO OFF)
endif()
option(QMLFI_BUILD_DEMO "Build the QmlFlightInstruments demo app" ${QMLFI_DEFAULT_BUILD_DEMO})

# Svg: every instrument image is an .svg
find_package(Qt6 REQUIRED COMPONENTS Quick Qml Svg)

# Turns on AUTOMOC (needed for the Q_OBJECT classes in Source/)
qt_standard_project_setup()

# Compiles QmlFlightInstruments.qrc
set(CMAKE_AUTORCC ON)

add_library(${PROJECT_NAME} OBJECT
    Source/PrimaryFlightData.cpp
    Source/PrimaryFlightData.h
    Source/Animation.cpp
    Source/Animation.h
    QmlFlightInstruments.qrc
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Source)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt6::Quick
    Qt6::Qml
    Qt6::Svg
)

# Demo app (only when built on its own, or with -DQMLFI_BUILD_DEMO=ON)
if(QMLFI_BUILD_DEMO)
    qt_add_executable(${PROJECT_NAME}Demo
        Source/Main.cpp
    )

    target_link_libraries(${PROJECT_NAME}Demo PRIVATE
        QmlFlightInstruments
    )

    # Normal .app on macOS, no console window on Windows
    set_target_properties(${PROJECT_NAME}Demo PROPERTIES
        MACOSX_BUNDLE TRUE
        WIN32_EXECUTABLE TRUE
    )
endif()