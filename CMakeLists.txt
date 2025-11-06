cmake_minimum_required(VERSION 3.15)
project(ObjectViewer)

set(CMAKE_CXX_STANDARD 14)

find_package(OpenGL REQUIRED)
find_package(Qt5 COMPONENTS Core Gui Widgets OpenGL REQUIRED)

include_directories(${OPENGL_INCLUDE_DIR})
include_directories(${Qt5Core_INCLUDE_DIRS})
include_directories(${Qt5Gui_INCLUDE_DIRS})
include_directories(${Qt5Widgets_INCLUDE_DIRS})
include_directories(${Qt5OpenGL_INCLUDE_DIRS})
# GLM
include_directories(libs/glm)

set(CMAKE_PREFIX_PATH /opt/homebrew/opt/qt@5)

set(SOURCE_FILES
        main.cpp
        src/AppController.cpp
        src/MainWindow.cpp
        src/OpenGLView.cpp
        src/ObjectData.cpp
        src/Scene.cpp
        src/ShaderManager.cpp
)

add_executable(ObjectViewer ${SOURCE_FILES}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ObjectViewer.rc
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ObjectViewer.icns
        )

target_link_libraries(ObjectViewer
        ${OPENGL_LIBRARIES}
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::OpenGL
)

set_target_properties(ObjectViewer PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_ICON_FILE ${CMAKE_CURRENT_SOURCE_DIR}/src/ObjectViewer.icns
)

install(TARGETS ObjectViewer
        BUNDLE DESTINATION .
)