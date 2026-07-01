cmake_minimum_required(VERSION 3.16)
project(EmployeeManagementSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "D:/Qt/6.11.1/mingw_64")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 (fallback to Qt5)
find_package(Qt6 COMPONENTS Core Gui Widgets Charts QUIET)
if(NOT Qt6_FOUND)
    find_package(Qt5 5.15 COMPONENTS Core Gui Widgets Charts REQUIRED)
    set(QT_VERSION_MAJOR 5)
else()
    set(QT_VERSION_MAJOR 6)
endif()

set(PROJECT_SOURCES
    main.cpp
    src/Employee.cpp
    src/Manager.cpp
    src/Developer.cpp
    src/Designer.cpp
    src/Analyst.cpp
    src/EmployeeRepository.cpp
    src/FileHandler.cpp
    src/EmployeeFactory.cpp
    src/DashboardWindow.cpp
    src/AddEmployeeDialog.cpp
    src/EmployeeTableModel.cpp
    src/EmployeeDetailDialog.cpp
    src/SearchFilterWidget.cpp
    src/ReportsWidget.cpp
    src/StyleManager.cpp
    src/Utilities.cpp
    include/Employee.h
    include/Manager.h
    include/Developer.h
    include/Designer.h
    include/Analyst.h
    include/EmployeeRepository.h
    include/FileHandler.h
    include/EmployeeFactory.h
    include/DashboardWindow.h
    include/AddEmployeeDialog.h
    include/EmployeeTableModel.h
    include/EmployeeDetailDialog.h
    include/SearchFilterWidget.h
    include/ReportsWidget.h
    include/StyleManager.h
    include/Utilities.h
    include/IDisplayable.h
    include/ISerializable.h
    resources/resources.qrc
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_executable(EmployeeManagementSystem MANUAL_FINALIZATION ${PROJECT_SOURCES})
    qt_finalize_executable(EmployeeManagementSystem)
else()
    add_executable(EmployeeManagementSystem ${PROJECT_SOURCES})
endif()

target_include_directories(EmployeeManagementSystem PRIVATE include)

if(QT_VERSION_MAJOR EQUAL 6)
    target_link_libraries(EmployeeManagementSystem PRIVATE
        Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Charts)
else()
    target_link_libraries(EmployeeManagementSystem PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Charts)
endif()

# Copy employees data file to build directory
configure_file(${CMAKE_SOURCE_DIR}/employees.json ${CMAKE_BINARY_DIR}/employees.json COPYONLY)
