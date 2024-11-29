// Copyright (C) 2023 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QToolButton>
#include <QMessageBox>

#include <QDir>
#include <QSettings>
#include <iostream>
#include "Chapter_headers.h"
using namespace Qt::StringLiterals;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    std::cout<<"start MainWindow"<<std::endl;
    ui->setupUi(this);
    setupWidget(this);
}


MainWindow::~MainWindow()
{
    
}
void MainWindow::setupWidget(QWidget *widget)
{
	setupWidgetLayoutAndStyle(widget);
	connectSignals(widget);
}
void MainWindow::setupWidgetLayoutAndStyle(QWidget * widget)
{
}
void MainWindow::connectSignals(QWidget * widget)
{
    connect(ui->pb_hellotriangle, &QPushButton::clicked, this, &MainWindow::hellotriangle);
    connect(ui->pb_glsl, &QPushButton::clicked, this, &MainWindow::glsl);

}

void MainWindow::hellotriangle(){
    std::cout<<"hellotriangle"<<std::endl;
    if(ui->openGLWidget){
        ui->gridLayout_3->removeWidget(ui->openGLWidget);
        delete ui->openGLWidget;
        ui->openGLWidget = nullptr;
    }
    HelloTriangle *openGLWidget = new HelloTriangle(this);
    openGLWidget->setMinimumSize(QSize(800, 600));
    ui->gridLayout_3->addWidget(openGLWidget, 2, 0, 1, 1); // 假设你有一个布局layout
    
}

void MainWindow::glsl(){
    std::cout<<"hellotriangle"<<std::endl;
    if(ui->openGLWidget){
        ui->gridLayout_3->removeWidget(ui->openGLWidget);
        delete ui->openGLWidget;
        ui->openGLWidget = nullptr;
    }
    GLWidget *openGLWidget = new GLWidget(this);
    openGLWidget->setMinimumSize(QSize(800, 600));
    ui->gridLayout_3->addWidget(openGLWidget, 2, 0, 1, 1); // 假设你有一个布局layout
    
}
