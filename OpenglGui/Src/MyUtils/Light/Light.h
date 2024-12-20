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
    void print( ) const;

public:
    float constant;
    float linear;
    float quadratic;
};

QMap< int, BasicLight > BasicLight_Map = {
    { 7, BasicLight(1.0, 0.7, 1.8) },
    { 13, BasicLight(1.0, 0.35, 0.44) },
    { 20, BasicLight(1.0, 0.22, 0.20) },
    { 32, BasicLight(1.0, 0.14, 0.07) },
    { 50, BasicLight(1.0, 0.09, 0.032) },
    { 65, BasicLight(1.0, 0.07, 0.017) },
    { 100, BasicLight(1.0, 0.045, 0.0075) },
    { 160, BasicLight(1.0, 0.027, 0.0028) },
    { 200, BasicLight(1.0, 0.022, 0.0019) },
    { 325, BasicLight(1.0, 0.014, 0.0007) },
    { 600, BasicLight(1.0, 0.007, 0.0002) },
    { 3250, BasicLight(1.0, 0.0014, 0.000007) }
};

class Light
{
public:
    explicit Light(QString          _name    = "default_light",
                   const QVector3D &ambient  = QVector3D(0.1, 0.1, 0.1),
                   const QVector3D &diffuse  = QVector3D(0.5, 0.5, 0.5),
                   const QVector3D &specular = QVector3D(1.0, 1.0, 1.0))
        : enabled(true), name(_name), ambient(ambient), diffuse(diffuse), specular(specular) {}

    // 检查光源是否启用
    bool isEnabled( ) const;
    void print_info( );

public:
    bool enabled;
    void set_basic_clq(int level)
    {
        QList< int > level_list = { 7, 13, 20, 32, 50, 65, 100, 160, 200, 325, 600, 3250 };
        basic_clq               = BasicLight_Map[level_list[level]];
    }

public:
    QString    name;
    BasicLight basic_clq;    // constant,linear,quadratic
    QVector3D  ambient;
    QVector3D  diffuse;
    QVector3D  specular;
};

class Direction_Light : public Light
{
public:
    // 构造函数
    explicit Direction_Light(QString _name, const QVector3D &_LightDirection = QVector3D(0, 0, -1),
                             const QVector3D &ambient  = QVector3D(0.1, 0.1, 0.1),
                             const QVector3D &diffuse  = QVector3D(0.5, 0.5, 0.5),
                             const QVector3D &specular = QVector3D(1.0, 1.0, 1.0))
        : Light(_name, ambient, diffuse, specular), LightDirection(_LightDirection) {}
    void print( );

public:
    QVector3D LightDirection;
};

class Point_Light : public Light
{
public:
    // 构造函数
    explicit Point_Light(QString          _name,
                         const QVector3D &_LightPosition  = QVector3D(0, 0, 1),
                         const QVector3D &_LightDirection = QVector3D(0, 0, -1),
                         const QVector3D &ambient         = QVector3D(0.1, 0.1, 0.1),
                         const QVector3D &diffuse         = QVector3D(0.5, 0.5, 0.5),
                         const QVector3D &specular        = QVector3D(1.0, 1.0, 1.0))
        : Light(_name, ambient, diffuse, specular),
          LightPosition(_LightPosition),
          LightDirection(_LightDirection) {}
    void print( );

public:
    QVector3D LightPosition;
    QVector3D LightDirection;
};

class Spot_Light : public Light
{
public:
    // 构造函数
    explicit Spot_Light(QString          _name,
                        const QVector3D &_LightPosition  = QVector3D(0, 0, 1),
                        const QVector3D &_LightDirection = QVector3D(0, 0, -1),
                        float            _cutOff         = 10,
                        float            _outerCutOff    = 15,
                        const QVector3D &ambient         = QVector3D(0.1, 0.1, 0.1),
                        const QVector3D &diffuse         = QVector3D(0.5, 0.5, 0.5),
                        const QVector3D &specular        = QVector3D(1.0, 1.0, 1.0))
        : Light(_name, ambient, diffuse, specular),
          LightPosition(_LightPosition),
          LightDirection(_LightDirection),
          cutOff(_cutOff),
          outerCutOff(_outerCutOff) {}
    void print( );

public:
    QVector3D LightPosition;
    QVector3D LightDirection;
    float     cutOff;
    float     outerCutOff;
};
