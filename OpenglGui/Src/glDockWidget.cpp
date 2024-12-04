#include "glDockWidget.h"

glDockWidget::glDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::glDockWidget)
{
    ui->setupUi(this);
    setupWidget(this);
}

glDockWidget::~glDockWidget()
{
}
void glDockWidget::setupWidget(QWidget *widget)
{
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void glDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}

void glDockWidget::create_tool_example(QWidget *widget)
{
    QWidget *panel = new QWidget();
    int index = ui->toolBox->indexOf(ui->tool_example);
    std::cout << "ui->toolBox is " << index << std::endl;
    ui->toolBox->removeItem(index);
    delete ui->tool_example;
    ui->tool_example = nullptr;
    QVBoxLayout *layout = new QVBoxLayout(panel);
    example_buttoms.clear();

    for (int i = 0; i < buttomlist.size(); i++)
    {
        example_buttoms.push_back(new QPushButton(ui->tool_example));
        example_buttoms[i]->setObjectName(buttomlist[i]);
        example_buttoms[i]->setText(QCoreApplication::translate(DockWidgetName.toUtf8().constData(), buttom_name_list[i].toUtf8().constData(), nullptr));
        layout->addWidget(example_buttoms[i]);
    }
    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);
    ui->tool_example = panel;
    if (ui->tool_example)
    {
        ui->toolBox->insertItem(0, ui->tool_example, QString::fromUtf8("示例"));
    }
    ui->toolBox->setCurrentIndex(0);
}

void glDockWidget::refresh_tool_control(GLWidget *widget)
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
