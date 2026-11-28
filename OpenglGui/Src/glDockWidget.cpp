#include "glDockWidget.h"
#include "ExampleRegistry.h"
#include "Manager.h"

#include <QTextDocument>

namespace
{
const char *kNotePlaceholder =
    "选择上方列表中的示例后，这里显示该示例的说明：\n"
    "演示什么、怎么交互、容易踩的坑。";

// 右栏工具盒的舒适宽度：备注正文一行能放下 25~30 个汉字，
// 参数页的「标签 + 滑块 + 数值」也不会挤在一起。
constexpr int kMinToolBoxWidth = 360;

// 长英文名（Geometry_Shader_environment_mapping 这种）没有空格，QLabel 找不到换行点会直接截断。
// 在下划线/连字符后面塞一个零宽空格，给排版一个可断行的位置，显示出来还是原样。
QString breakable(const QString &text)
{
    QString out;
    out.reserve(text.size() + 8);
    for (const QChar &c : text)
    {
        out.append(c);
        if (c == QLatin1Char('_') || c == QLatin1Char('-'))
        {
            out.append(QChar(0x200B));
        }
    }
    return out;
}
} // namespace

glDockWidget::glDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::glDockWidget)
{
    ui->setupUi(this);

    // 备注页只读：它是说明文字，不是输入框
    ui->textEdit->setReadOnly(true);
    // 正文左右别再留一层内边距，否则文字被挤在窄窄一条里
    ui->verticalLayout->setContentsMargins(4, 6, 4, 4);
    ui->textEdit->document()->setDocumentMargin(8);

    // 顶部：章节一行（大、加粗）+ 当前示例一行（小），两行都允许换行
    QFont chapterFont = ui->lb_chapter->font();
    chapterFont.setBold(true);
    if (chapterFont.pointSizeF() > 0)
    {
        chapterFont.setPointSizeF(chapterFont.pointSizeF() + 2.0);
    }
    else if (chapterFont.pixelSize() > 0)
    {
        chapterFont.setPixelSize(chapterFont.pixelSize() + 3);
    }
    ui->lb_chapter->setFont(chapterFont);

    // 顶部两行标题固定高度，剩下的空间都给下面的工具盒
    ui->gridLayout_4->setRowStretch(0, 0);
    ui->gridLayout_4->setRowStretch(1, 0);
    ui->gridLayout_4->setRowStretch(2, 1);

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
    m_exampleListWidth = qMax(widest + 36, kMinToolBoxWidth);
    ui->toolBox->setMinimumWidth(m_exampleListWidth);
    ui->dw_example->setMinimumWidth(m_exampleListWidth + 16);

    resetCurrentExample();
}

void glDockWidget::setCurrentExample(const QString &key)
{
    m_currentExampleKey = key;

    const ExampleInfo *info = ExampleRegistry::find(key);
    const QString chapter = ExampleRegistry::chapterTitle(key);

    ui->lb_chapter->setText(breakable(chapter.isEmpty() ? QStringLiteral("示例") : chapter));
    ui->lb_example->setText(breakable(info ? info->fullName() : key));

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
    ui->lb_chapter->setText(breakable(chapter.isEmpty() ? QStringLiteral("示例") : chapter));
    ui->lb_example->setText(QStringLiteral("未选择示例，请在上方列表中点选"));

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
        // 先按示例列表和参数页的实际需要定一个稳定宽度：
        // 原来用 width()+20 会随着每次点示例一路变宽，这里改成每次算出同一个目标宽度。
        const int panelNeed = ui->tool_control->minimumSizeHint().width() + 12;
        ui->toolBox->setFixedWidth(qMax(m_exampleListWidth, panelNeed));

        // qDebug() << "4 ui->tool_control Size  adjustSize():" << ui->tool_control->size();
        // qDebug() << "4 ui->toolBox Size  adjustSize():" << ui->toolBox->size();
    }
    else
    {
        qDebug() << DockWidgetName << " refresh_tool_control failed!";
    }
}
