# Copyright (C) 2022 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

cmake_minimum_required(VERSION 3.16)
### GladImGui ###
SET (ProName OpenglGui)
project(${ProName} LANGUAGES CXX)
find_package(Qt6 REQUIRED COMPONENTS Core Gui OpenGL OpenGLWidgets Widgets)
qt_standard_project_setup()
INCLUDE_DIRECTORIES(
)
SET(SRC
	Src/main.cpp
	Src/openglwindow.h
	Src/openglwindow.cpp
	Src/mainwindow.h
	Src/mainwindow.cpp
	Src/glwidget.h
	Src/glwidget.cpp
	)
SET(UI_FILES
	Src/mainwindow.ui
)
qt6_add_resources(RESOURCE_FILES res.qrc)
#设置输出的格式 exe  
qt_add_executable(${ProName}
	${SRC} ${UI_FILES}
)
target_sources(${ProName} PRIVATE ${RESOURCE_FILES})
set_target_properties(${ProName} PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
	LINK_FLAGS_DEBUG "/SUBSYSTEM:CONSOLE"
    LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS"
)

target_link_libraries(${ProName} PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    Qt6::Widgets
)