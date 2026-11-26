cmake_minimum_required(VERSION 3.16)

project(TripInfo VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Location Positioning Network Test)

qt_standard_project_setup(REQUIRES 6.10)

enable_testing()

if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

# Backend: everything that is not UI, so tests can link it
qt_add_library(tripinfo_core STATIC
    roadworks.h roadworks.cpp
    roadWorkAPI.h roadWorkAPI.cpp
    weatherwarnings.h weatherwarnings.cpp
    weatherapi.h weatherapi.cpp
    routecheck.h
    routecheck.cpp
)
target_include_directories(tripinfo_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(tripinfo_core PUBLIC Qt6::Core Qt6::Network Qt6::Positioning)

qt_add_executable(appTripInfo main.cpp)

qt_add_qml_module(appTripInfo
    URI TripInfo
    QML_FILES Main.qml
    SOURCES
)

set_target_properties(appTripInfo PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

find_package(Qt6 REQUIRED COMPONENTS
Gui
Quick
Location
Positioning
)

target_link_libraries(appTripInfo PRIVATE tripinfo_core Qt6::Quick Qt6::Location Qt6::Network Qt6::Gui)

install(TARGETS appTripInfo
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

add_subdirectory(tests)