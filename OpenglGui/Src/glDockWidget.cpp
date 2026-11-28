#include "glDockWidget.h"
#include "ExampleRegistry.h"
#include "Manager.h"

namespace
{
const char *kNotePlaceholder =
    "选择上方列表中的示例后，这里显示该示例的说明：\n"
    "演示什么、怎么交互、容易踩的坑。";
}

glDockWidget::glDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::glDockWidget)
{
    ui->setupUi(this);

    // 备注页只读：它是说明文字，不是输入框
    ui->textEdit->setReadOnly(true);

    // 顶部标题固定高度，剩下的空间都给下面的工具盒
    ui->gridLayout_4->setRowStretch(0, 0);
    ui->gridLayout_4->setRowStretch(1, 1);

    resetCurrentExample();
}

glDockWidget::~glDockWidget()
{
}

void glDockWidget::create_tool_example(QWidget *widget)
{
    QWidget *panel = new QWidget();
    int index = ui->toolBox->indexOf(ui->tool_example);
    // std::cout << "ui->toolBox is " << index << std::endl;
    ui->toolBox->removeItem(index);
    delete ui->tool_example;
    ui->tool_example = nullptr;
    QVBoxLayout *layout = new QVBoxLayout(panel);
    example_buttoms.clear();

    for (int i = 0; i < button_list.size(); i++)
    {
        const QString key = button_list[i];
        const QString fallback = button_name_list.value(i, key);
        const QString text = ExampleRegistry::buttonText(key, fallback);

        example_buttoms.push_back(new QPushButton(ui->tool_example));
        example_buttoms[i]->setObjectName(key);
        example_buttoms[i]->setText(QCoreApplication::translate(DockWidgetName.toUtf8().constData(), text.toUtf8().constData(), nullptr));
        // 完整标题（中文 + 英文）和备注首段放进提示，列表里只留编号和中文名，避免按钮被撑太宽
        example_buttoms[i]->setToolTip(ExampleRegistry::toolTip(key, fallback));
        // 同组互斥，当前示例保持按下状态，一眼能看出在放哪一个
        example_buttoms[i]->setCheckable(true);
        example_buttoms[i]->setAutoExclusive(true);
        layout->addWidget(example_buttoms[i]);

        connect(example_buttoms[i], &QPushButton::clicked, this, [this, key]()
                { setCurrentExample(key); });
    }
    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);
    ui->tool_example = panel;
    if (ui->tool_example)
    {
        ui->toolBox->insertItem(0, ui->tool_example, QString::fromUtf8("示例"));
    }
    ui->toolBox->setCurrentIndex(0);

    // 记下最长那条示例标题需要多宽，后面别把工具盒挤窄
    int widest = 0;
    for (QPushButton *button : example_buttoms)
    {
        widest = qMax(widest, button->sizeHint().width());
    }
    m_exampleListWidth = widest + 36;
    ui->toolBox->setMinimumWidth(m_exampleListWidth);
    ui->dw_example->setMinimumWidth(m_exampleListWidth + 24);

    resetCurrentExample();
}

void glDockWidget::setCurrentExample(const QString &key)
{
    m_currentExampleKey = key;

    const ExampleInfo *info = ExampleRegistry::find(key);
    QString header = info ? info->fullName().toHtmlEscaped() : key.toHtmlEscaped();

    QString text = QStringLiteral("<b>%1</b>").arg(header);
    const QString chapter = ExampleRegistry::chapterTitle(key);
    if (!chapter.isEmpty())
    {
        text += QStringLiteral("<br/><span style=\"font-size:11px;\">%1</span>").arg(chapter.toHtmlEscaped());
    }
    ui->lb_example_title->setText(text);

    ui->textEdit->setPlainText(ExampleRegistry::noteText(key));

    // 让被选中的按钮保持按下态（tooltip 之外的第二重指示）
    for (QPushButton *button : example_buttoms)
    {
        if (button != nullptr && button->objectName() == key)
        {
            button->setChecked(true);
            break;
        }
    }
}

void glDockWidget::resetCurrentExample()
{
    m_currentExampleKey.clear();

    const QString chapter = ExampleRegistry::chapterTitle(button_list.value(0));
    QString text;
    if (!chapter.isEmpty())
    {
        text = QStringLiteral("<b>%1</b><br/>").arg(chapter.toHtmlEscaped());
    }
    text += QStringLiteral("<span style=\"font-size:11px;\">未选择示例，请在上方列表中点选</span>");
    ui->lb_example_title->setText(text);

    ui->textEdit->setPlainText(QString::fromUtf8(kNotePlaceholder));
}

void glDockWidget::refresh_tool_control(GLWidget *widget)
{
    QWidget *newControl = widget->createControlPanel();

    if (newControl) // 如果新的控制面板创建成功
    {
        // qDebug() << "newControl Size before adjustSize():" << newControl->size();
        int index = ui->toolBox->indexOf(ui->tool_control);
        if (index != -1) // 确保ui->tool_control已经在toolBox中
        {
            ui->toolBox->removeItem(index);
            ui->tool_control->deleteLater();
        }
        // newControl->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        ui->tool_control = newControl; // 更新ui->tool_control为新的控件
        // qDebug() << "1 ui->tool_control Size before adjustSize():" << ui->tool_control->size();

        ui->toolBox->insertItem(1, ui->tool_control, QString::fromUtf8("\347\244\272\344\276\213\345\217\202\346\225\260"));
        ui->toolBox->setCurrentIndex(1);
        // ui->tool_control->setFixedWidth(ui->tool_control->width() + 20);
        // qDebug() << "2 ui->tool_control Size before adjustSize():" << ui->tool_control->size();
        // qDebug() << "2 ui->toolBox Size before adjustSize():" << ui->toolBox->size();
        // qDebug() << "3 ui->toolBox Size before adjustSize():" << ui->toolBox->size();

        Manager::get_instance()->mainWindow->adjustSize();
        // 参数页有内容时适当加宽，但不要窄到把示例标题挤断
        ui->toolBox->setFixedWidth(qMax(ui->toolBox->width() + 20, m_exampleListWidth));

        // qDebug() << "4 ui->tool_control Size  adjustSize():" << ui->tool_control->size();
        // qDebug() << "4 ui->toolBox Size  adjustSize():" << ui->toolBox->size();
    }
    else
    {
        qDebug() << DockWidgetName << " refresh_tool_control failed!";
    }
}
