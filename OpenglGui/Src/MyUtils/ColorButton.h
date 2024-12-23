#ifndef COLORBUTTON_H
#define COLORBUTTON_H

#include <QApplication>
#include <QPushButton>
#include <QColorDialog>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QVector3D>
class ColorButton : public QWidget
{
    Q_OBJECT

public:
    // 构造函数声明
    explicit ColorButton(QString title, QVector3D color = QVector3D(255, 255, 255), QWidget *parent = nullptr, bool _enabled = true);

public:
    QColor RGBToColor(QVector3D vector);

signals:
    void color_changed();
public slots:
    void changeColor();
    // 设置颜色接口
    void setColor(QColor color);
    // 获取颜色接口
    QVector3D getColor() const;
    void set_enable(bool enable)
    {
        dialog_enabled = enable;
    }

private:
    QString titlename;
    QPushButton *button;
    QLabel *label;
    QLabel *colorlabel;
    QColor currentColor; // 用于存储当前颜色
    bool dialog_enabled = true;
};

#endif // COLORBUTTON_H
