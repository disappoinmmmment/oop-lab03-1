cmake_minimum_required(VERSION 3.16)
project(Circles31 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(Circles31 MACOSX_BUNDLE
    main.cpp widget.cpp widget.h ccircle.cpp ccircle.h mystorage.h
)
target_link_libraries(Circles31 PRIVATE Qt6::Widgets)
