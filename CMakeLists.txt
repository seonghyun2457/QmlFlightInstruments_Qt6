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

if(NOT QT_QML_OUTPUT_DIRECTORY)
    set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)
endif()

# QML files
# Public types: usable from other projects with "import QmlFlightInstruments"
set(QMLFI_PUBLIC_QML
    # Basic six
    Qml/BasicSix/AirspeedIndicator.qml
    Qml/BasicSix/AttitudeIndicator.qml
    Qml/BasicSix/Altimeter.qml
    Qml/BasicSix/TurnCoordinator.qml
    Qml/BasicSix/HeadingIndicator.qml
    Qml/BasicSix/VerticalSpeedIndicator.qml

    # EFIS
    Qml/EFIS/EADI/ElectronicAttitudeDirectionIndicator.qml
    Qml/EFIS/EHSI/ElectronicHorizontalSituationIndicator.qml

    # Engine / misc gauges
    Qml/Misc/TankGauge/TankGauge.qml
    Qml/Misc/EgtFuelFlowGauge/EgtFuelFlowGauge.qml
    Qml/Misc/PropellerGauge/PropellerGauge.qml
    Qml/Misc/VacAmpGauge/VacAmpGauge.qml
    Qml/Misc/TemperaturePressureGauge/TemperaturePressureGauge.qml
)

# Internal files: building blocks of the public types and the demo windows.
# They are packed into the module but not registered as types, because several
# share a name (e.g. four CustomImage.qml). The public types still reach them
# through their relative imports.
set(QMLFI_INTERNAL_QML
    # Demo windows (loaded by Source/Main.cpp)
    Qml/BasicSix.qml
    Qml/EFIS.qml
    Qml/Misc.qml

    Qml/BasicSix/CustomImage.qml

    Qml/EFIS/EADI/AirspeedIndicator.qml
    Qml/EFIS/EADI/Altimeter.qml
    Qml/EFIS/EADI/AttitudeIndicator.qml
    Qml/EFIS/EADI/CustomImage.qml
    Qml/EFIS/EADI/HeadingIndicator.qml
    Qml/EFIS/EADI/Labels.qml
    Qml/EFIS/EADI/VerticalSpeedIndicator.qml
    Qml/EFIS/EHSI/CustomImage.qml
    Qml/EFIS/EHSI/Labels.qml

    Qml/Misc/TankGauge/BaseTankGauge.qml
    Qml/Misc/TankGauge/LeftTankGauge.qml
    Qml/Misc/TankGauge/RightTankGauge.qml
    Qml/Misc/EgtFuelFlowGauge/EgtGauge.qml
    Qml/Misc/EgtFuelFlowGauge/FuelFlowGauge.qml
    Qml/Misc/PropellerGauge/PropellerGaugeStyle.qml
    Qml/Misc/VacAmpGauge/AmpGauge.qml
    Qml/Misc/VacAmpGauge/VacGauge.qml
    Qml/Misc/TemperaturePressureGauge/PressureGauge.qml
    Qml/Misc/TemperaturePressureGauge/TemperatureGauge.qml

    Qml/Misc/Util/CircularGauge.qml
    Qml/Misc/Util/CustomCanvas.qml
    Qml/Misc/Util/CustomForeground.qml
    Qml/Misc/Util/CustomImage.qml
    Qml/Misc/Util/CustomNeedle.qml
    Qml/Misc/Util/CustomText.qml
    Qml/Misc/Util/GaugeMask.qml

    Qml/Util/CustomComboBox.qml
    Qml/Util/CustomSpinBox.qml
    Qml/Util/CustomText.qml
    Qml/Util/SpinBoxControls.qml
)

set_source_files_properties(${QMLFI_INTERNAL_QML} PROPERTIES
    QT_QML_SKIP_QMLDIR_ENTRY TRUE
)

qt_add_library(${PROJECT_NAME} STATIC)

qt_add_qml_module(${PROJECT_NAME}
    URI QmlFlightInstruments
    VERSION 1.0
    RESOURCE_PREFIX /qt/qml
    # The module only contains QML files, so no plugin is needed. Without one,
    # a parent project just links the library: no Q_IMPORT_QML_PLUGIN needed.
    NO_PLUGIN
    QML_FILES
        ${QMLFI_PUBLIC_QML}
        ${QMLFI_INTERNAL_QML}
    SOURCES
        Source/PrimaryFlightData.cpp
        Source/PrimaryFlightData.h
        Source/Animation.cpp
        Source/Animation.h
        Source/AirspeedIndicator.h
        Source/AirspeedIndicator.cpp
        Source/Altimeter.h
        Source/Altimeter.cpp
        Source/AttitudeIndicator.h
        Source/AttitudeIndicator.cpp
        Source/ElectronicAttitudeDirectorIndicator.h
        Source/ElectronicAttitudeDirectorIndicator.cpp
        Source/ElectronicHorizontalSituationIndicator.h
        Source/ElectronicHorizontalSituationIndicator.cpp
        Source/HeadingIndicator.h
        Source/HeadingIndicator.cpp
        Source/PrimaryFlightData.h
        Source/PrimaryFlightData.cpp
        Source/TurnCoordinator.h
        Source/TurnCoordinator.cpp
        Source/VerticalSpeedIndicator.h
        Source/VerticalSpeedIndicator.cpp
        Source/ElectronicFlightInstrumentSystem.h
        Source/ElectronicFlightInstrumentSystem.cpp
)

# Images and fonts keep their old paths (qrc:/Resources/...), which the QML
# files use directly.
file(GLOB_RECURSE QMLFI_ASSETS
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    CONFIGURE_DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/Resources/*
)
qt_add_resources(${PROJECT_NAME} "qmlflightinstruments_assets"
    PREFIX "/"
    FILES ${QMLFI_ASSETS}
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