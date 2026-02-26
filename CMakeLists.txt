cmake_minimum_required(VERSION 3.16)

project(VectorGraphicsEditor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui Core)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/Shape.cpp
    src/ShapeFactory.cpp
    src/Commands.cpp
    src/CanvasView.cpp
    src/CanvasScene.cpp
    src/EditorState.cpp
    src/GroupShape.cpp
)

set(HEADERS
    src/MainWindow.h
    src/Shape.h
    src/ShapeFactory.h
    src/Commands.h
    src/CanvasView.h
    src/CanvasScene.h
    src/EditorState.h
    src/GroupShape.h
)

# Handle UI files if we used .ui, but we will code UI manually for better control
# set(FORMS window.ui)

add_executable(VectorGraphicsEditor ${SOURCES} ${HEADERS})

target_link_libraries(VectorGraphicsEditor PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)

# Enable console for debugging, disable for release if needed
# set_target_properties(VectorGraphicsEditor PROPERTIES WIN32_EXECUTABLE ON)
