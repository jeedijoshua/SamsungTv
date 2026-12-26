cmake_minimum_required(VERSION 3.21)
project(KantOS VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options($<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang,GNU>:-Wall> $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang,GNU>:-Wextra> $<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang,GNU>:-Wpedantic>)

option(KANTOS_BUILD_TESTS "Build unit tests" ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 Network)

add_library(kantos_core STATIC
    core/ApplicationRegistry.cpp
    core/ApplicationManager.cpp
    core/EnvironmentalStateManager.h
    core/UserPreferences.h
    core/ClockService.cpp
    core/OverlayController.h
    core/Navigation.cpp
    services/MockServices.cpp
    services/ScreenSharingService.cpp
    services/SystemControls.h
    services/PhonePairingService.h
    services/WeatherService.h
    platform/Backend.cpp
    platform/RemoteInput.cpp
)
target_include_directories(kantos_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kantos_core PUBLIC Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Network)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_resources(KANTOS_RESOURCES frontend/qml.qrc)
else()
    qt5_add_resources(KANTOS_RESOURCES frontend/qml.qrc)
endif()

if(QT_VERSION_MAJOR EQUAL 6)
    find_package(Qt6 QUIET COMPONENTS Multimedia)
endif()
add_executable(kantos main.cpp ${KANTOS_RESOURCES})
target_link_libraries(kantos PRIVATE kantos_core Qt${QT_VERSION_MAJOR}::Qml Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::QuickControls2)
if(TARGET Qt6::Multimedia)
    target_link_libraries(kantos PRIVATE Qt6::Multimedia)
    target_compile_definitions(kantos PRIVATE KANTOS_MULTIMEDIA=1)
endif()
set_target_properties(kantos PROPERTIES MACOSX_BUNDLE TRUE)

if(KANTOS_BUILD_TESTS)
    enable_testing()
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)
    add_executable(kantos_tests tests/CoreTests.cpp)
    target_link_libraries(kantos_tests PRIVATE kantos_core Qt${QT_VERSION_MAJOR}::Test)
    add_test(NAME kantos_core COMMAND kantos_tests)
endif()
