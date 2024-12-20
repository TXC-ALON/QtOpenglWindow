#pragma once
#include <iostream>
#include <QVector3D>
#include <QMap>
#include <QString>
class BasicLight
{
public:
    // 默认构造函数
    BasicLight(double c = 1.0, double l = 0.7, double q = 1.8)
        : constant(c), linear(l), quadratic(q) {}

    // 成员函数，用于输出光的参数
    void print() const;

public:
    float constant;
    float linear;
    float quadratic;
};

extern QMap<int, BasicLight> BasicLight_Map;

class Light
{
public:
    explicit Light(QString _name = "default_light",
                   const QVector3D &ambient = QVector3D(0.1, 0.1, 0.1),
                   const QVector3D &diffuse = QVector3D(0.5, 0.5, 0.5),
                   const QVector3D &specular = QVector3D(1.0, 1.0, 1.0))
        : enabled(true), name(_name), ambient(ambient), diffuse(diffuse), specular(specular)
    {
        set_basic_clq(0);
    }

    // 检查光源是否启用
    bool isEnabled() const;
    void print_info();

public:
    bool enabled;
    void set_basic_clq(int level)
    {
        QList<int> level_list = {7, 13, 20, 32, 50, 65, 100, 160, 200, 325, 600, 3250};
        basic_clq = BasicLight_Map[level_list[level]];
        constant = basic_clq.constant;
        linear = basic_clq.linear;
        quadratic = basic_clq.quadratic;
    }

public:
    QString name;
    BasicLight basic_clq; // constant,linear,quadratic
    float constant;
    float linear;
    float quadratic;
    QVector3D ambient;
    QVector3D diffuse;
    QVector3D specular;
};

class Direction_Light : public Light
{
public:
    // 构造函数
    explicit Direction_Light(QString _name = "default_directionlight",
                             const QVector3D &_LightDirection = QVector3D(0, 0, -1),
                             const QVector3D &ambient = QVector3D(0.1, 0.1, 0.1),
                             const QVector3D &diffuse = QVector3D(0.5, 0.5, 0.5),
                             const QVector3D &specular = QVector3D(1.0, 1.0, 1.0))
        : Light(_name, ambient, diffuse, specular), direction(_LightDirection) {}
    void print();

public:
    QVector3D direction;
};

class Point_Light : public Light
{
public:
    // 构造函数
    explicit Point_Light(QString _name = "default_pointlight",
                         const QVector3D &_LightPosition = QVector3D(0, 0, 1),
                         const QVector3D &_LightDirection = QVector3D(0, 0, -1),
                         const QVector3D &ambient = QVector3D(0.1, 0.1, 0.1),
                         const QVector3D &diffuse = QVector3D(0.5, 0.5, 0.5),
                         const QVector3D &specular = QVector3D(1.0, 1.0, 1.0))
        : Light(_name, ambient, diffuse, specular),
          position(_LightPosition),
          direction(_LightDirection) {}
    void print();

public:
    QVector3D position;
    QVector3D direction;
};

class Spot_Light : public Light
{
public:
    // 构造函数
    explicit Spot_Light(QString _name = "default_spotlight",
                        const QVector3D &_LightPosition = QVector3D(0, 0, 1),
                        const QVector3D &_LightDirection = QVector3D(0, 0, -1),
                        float _cutOff = 10,
                        float _outerCutOff = 15,
                        const QVector3D &ambient = QVector3D(0.1, 0.1, 0.1),
                        const QVector3D &diffuse = QVector3D(0.5, 0.5, 0.5),
                        const QVector3D &specular = QVector3D(1.0, 1.0, 1.0))
        : Light(_name, ambient, diffuse, specular),
          position(_LightPosition),
          direction(_LightDirection),
          cutOff(_cutOff),
          outerCutOff(_outerCutOff) {}
    void print();

public:
    QVector3D position;
    QVector3D direction;
    float cutOff;
    float outerCutOff;
};
