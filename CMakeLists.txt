cmake_minimum_required(VERSION 3.19)
project(holamundo LANGUAGES CXX)

set(CMAKE_AUTOMOC on)
set(CMAKE_AUTOUIC on)
set(CMAKE_AUTORCC on)

find_package(Qt5 5.15 REQUIRED COMPONENTS Core Widgets Sql)



add_executable(holamundo
    WIN32 MACOSX_BUNDLE
    main.cpp
    dialog.cpp
    dialog.h
    dialog.ui
    mainwindow.h mainwindow.cpp mainwindow.ui
    recursos.qrc
)

target_link_libraries(holamundo
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
)

include(GNUInstallDirs)

install(TARGETS holamundo
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
