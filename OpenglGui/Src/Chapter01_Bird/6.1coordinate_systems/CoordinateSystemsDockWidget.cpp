#include "CoordinateSystemsDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>

CoordinateSystemsDockWidget::CoordinateSystemsDockWidget(QWidget *parent)
    : glDockWidget(parent),
{
    setupWidget(this);
}

CoordinateSystemsDockWidget::~CoordinateSystemsDockWidget()
{
}
void CoordinateSystemsDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void CoordinateSystemsDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void CoordinateSystemsDockWidget::connectSignals(QWidget *widget)
{
    // connect(ui->pb_CoordinateSystems, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems);
    // connect(ui->pb_CoordinateSystemsDepth, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems_depth);
    // connect(ui->pb_CoordinateSystemsExercise, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems_exercise);
    connect(example_buttoms[0], &QPushButton::clicked, this, &CoordinateSystemsDockWidget::pb_CoordinateSystems_clicked);
    connect(example_buttoms[1], &QPushButton::clicked, this, &CoordinateSystemsDockWidget::pb_CoordinateSystemsDepth_clicked);
    connect(example_buttoms[2], &QPushButton::clicked, this, &CoordinateSystemsDockWidget::pb_CoordinateSystemsExercise_clicked);
}
void CoordinateSystemsDockWidget::clearControlLayout()
{
    int index = ui->toolBox->indexOf(ui->tool_control);
    ui->toolBox->removeItem(index);
    delete ui->tool_control;
    ui->tool_control = nullptr;
}

void CoordinateSystemsDockWidget::setupDepthControls()
{
    clearControlLayout();
    ui->tool_control = new QWidget();
    ui->tool_control->setObjectName("tool_control");
    ui->tool_control->setGeometry(QRect(0, 0, 98, 41));
    ui->verticalLayout_2 = new QVBoxLayout(ui->tool_control);
    ui->verticalLayout_2->setObjectName("verticalLayout_2");
    QPushButton *button1 = new QPushButton("Button 1");
    QPushButton *button2 = new QPushButton("Button 2");
    QPushButton *button3 = new QPushButton("Button 3");
    QSlider *slider1 = new QSlider(Qt::Horizontal);
    QSlider *slider2 = new QSlider(Qt::Horizontal);
    ui->verticalLayout_2->addWidget(button1);
    ui->verticalLayout_2->addWidget(button2);
    ui->verticalLayout_2->addWidget(button3);
    ui->verticalLayout_2->addWidget(slider1);
    ui->verticalLayout_2->addWidget(slider2);

    ui->toolBox->addItem(ui->tool_control, QString::fromUtf8("\347\244\272\344\276\213\345\217\202\346\225\260"));
}

void CoordinateSystemsDockWidget::setupExerciseControls()
{
    clearControlLayout();
    ui->tool_control = new QWidget();
    ui->tool_control->setObjectName("tool_control");
    ui->tool_control->setGeometry(QRect(0, 0, 98, 41));
    ui->verticalLayout_2 = new QVBoxLayout(ui->tool_control);
    ui->verticalLayout_2->setObjectName("verticalLayout_2");
    ui->pushButton_7 = new QPushButton(ui->tool_control);
    ui->pushButton_7->setObjectName("dddd");
    ui->verticalLayout_2->addWidget(ui->pushButton_7);
    ui->toolBox->addItem(ui->tool_control, QString::fromUtf8("\347\244\272\344\276\213\345\217\202\346\225\260"));
}

void CoordinateSystemsDockWidget::create_tool_example(QWidget *widget)
{
    int index = ui->toolBox->indexOf(ui->tool_example);
    ui->toolBox->removeItem(index);
    ui->tool_example->deleteLater();
    ui->tool_example = nullptr;
    QVBoxLayout *layout = new QVBoxLayout(this);
    example_buttoms.clear();
    QStringList buttomlist = {"pb_CoordinateSystems", "pb_CoordinateSystemsDepth", "pb_CoordinateSystemsExercise"};
    for (int i = 0; i < buttomlist.size(); i++)
    {
        example_buttoms.push_back(new QPushButton(ui->tool_example));
        example_buttoms[i]->setObjectName(buttomlist[i]);
        layout->addWidget(example_buttoms[i]);
    }
    if (ui->tool_example)
    {
        ui->toolBox->insertItem(0, ui->tool_example, QString::fromUtf8("示例"));
    }
    ui->toolBox->setCurrentIndex(0);
}

void CoordinateSystemsDockWidget::refresh_tool_control(GLWidget *widget)
{
    int index = ui->toolBox->indexOf(ui->tool_control);
    ui->toolBox->removeItem(index);
    ui->tool_control->deleteLater();
    ui->tool_control = nullptr;
    ui->tool_control = widget->createControlPanel();
    if (ui->tool_control)
    {
        ui->toolBox->insertItem(1, ui->tool_control, QString::fromUtf8("\347\244\272\344\276\213\345\217\202\346\225\260"));
    }
    ui->toolBox->setCurrentIndex(1);
}

void CoordinateSystemsDockWidget::pb_CoordinateSystems_clicked()
{
    std::cout << "pb_CoordinateSystems_clicked" << std::endl;
    pCoordinateSystems = new CoordinateSystems(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCoordinateSystems);
}
void CoordinateSystemsDockWidget::pb_CoordinateSystemsDepth_clicked()
{
    std::cout << "on_pb_CoordinateSystemsDepth_clicked" << std::endl;
    pCoordinateSystemsDepth = new CoordinateSystemsDepth(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCoordinateSystemsDepth);
    refresh_tool_control(pCoordinateSystemsDepth);
}

void CoordinateSystemsDockWidget::pb_CoordinateSystemsExercise_clicked()
{
    std::cout << "on_pb_CoordinateSystemsExercise_clicked" << std::endl;
    pCoordinateSystemsExercise = new CoordinateSystemsExercise(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCoordinateSystemsExercise);
    refresh_tool_control(pCoordinateSystemsExercise);
    // clearControlLayout();
    // setupExerciseControls();
}