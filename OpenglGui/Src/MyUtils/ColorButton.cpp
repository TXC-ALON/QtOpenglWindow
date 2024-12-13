#include "ColorButton.h"

ColorButton::ColorButton(QString title, QWidget *parent)
    : QWidget(parent), label(new QLabel(title + ":", this)), button(new QPushButton("", this)), colorlabel(new QLabel("RGB: 255, 255, 255", this))
{
    button->setFixedSize(25, 25);                         // 设置按钮的固定大小为25x25像素
    label->setFixedWidth(label->sizeHint( ).width( ));    // 设置label的固定宽度
    QHBoxLayout *hLayout = new QHBoxLayout( );
    hLayout->addWidget(label);
    hLayout->addWidget(button);
    hLayout->addWidget(colorlabel);
    setLayout(hLayout);
    connect(button, &QPushButton::clicked, this, &ColorButton::changeColor);
}

void ColorButton::changeColor( )
{
    QColorDialog dialog;
    dialog.setCurrentColor(Qt::red);
    if (dialog.exec( ) == QColorDialog::Accepted)
    {
        QColor color = dialog.currentColor( );
        button->setStyleSheet(QString("background-color: %1").arg(color.name( )));
        colorlabel->setText(QString("RGB: %1, %2, %3").arg(color.red( )).arg(color.green( )).arg(color.blue( )));
    }
}
