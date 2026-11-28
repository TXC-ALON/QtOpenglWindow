#pragma once
#include <QObject>
#include <QWidget>
#include <QToolBox>
#include "glWidget.h"
#include "ui_glDockWidget.h"
#include <iostream>
namespace Ui
{
    class glDockWidget;
}
class glDockWidget : public QWidget
{
    Q_OBJECT
public:
    glDockWidget(QWidget *parent = nullptr);
    virtual ~glDockWidget();

public:
    virtual void create_tool_example(QWidget *widget);
    virtual void refresh_tool_control(GLWidget *widget);

    // 右栏顶部：标记当前正在演示的示例（编号 + 中文名 + 英文名 + 章节）
    void setCurrentExample(const QString &key);
    // 回到「未选择示例」的初始态（切换章节后右栏被重建时用）
    void resetCurrentExample();
    QString currentExampleKey() const { return m_currentExampleKey; }

private:
    virtual void initDockWidget() = 0;
    virtual void setupWidget(QWidget *widget) = 0;
    virtual void setupWidgetLayoutAndStyle(QWidget *widget) = 0;
    virtual void connectSignals(QWidget *widget) = 0;
public slots:
public:
    Ui::glDockWidget *ui;
    QString DockWidgetName = "-Default-";
    std::vector<QPushButton *> example_buttoms;
    QStringList button_list;
    QStringList button_name_list;

private:
    QString m_currentExampleKey;
    int m_exampleListWidth = 0; // 示例列表所需的最小宽度，避免按钮文字被挤断
};