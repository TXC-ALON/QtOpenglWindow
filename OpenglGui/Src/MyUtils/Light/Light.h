#pragma once
#include <iostream>
#include <QVector3D>
#include <QMap>

class BasicLight
{
public:
    float constant;
    float linear;
    float quadratic;

    // 默认构造函数
    BasicLight() : constant(0), linear(0), quadratic(0) {}

    // 带参数的构造函数
    BasicLight(double c, double l, double q) : constant(c), linear(l), quadratic(q) {}

    // 成员函数，用于输出光的参数
    void print() const
    {
        std::cout << "Constant: " << constant << ", Linear: " << linear << ", Quadratic: " << quadratic << std::endl;
    }

    // set和get函数
    void setConstant(float c) { constant = c; }
    float getConstant() const { return constant; }

    void setLinear(float l) { linear = l; }
    float getLinear() const { return linear; }

    void setQuadratic(float q) { quadratic = q; }
    float getQuadratic() const { return quadratic; }
};

QMap<int, BasicLight> data = {
    {7, BasicLight(1.0, 0.7, 1.8)},
    {13, BasicLight(1.0, 0.35, 0.44)},
    {20, BasicLight(1.0, 0.22, 0.20)},
    {32, BasicLight(1.0, 0.14, 0.07)},
    {50, BasicLight(1.0, 0.09, 0.032)},
    {65, BasicLight(1.0, 0.07, 0.017)},
    {100, BasicLight(1.0, 0.045, 0.0075)},
    {160, BasicLight(1.0, 0.027, 0.0028)},
    {200, BasicLight(1.0, 0.022, 0.0019)},
    {325, BasicLight(1.0, 0.014, 0.0007)},
    {600, BasicLight(1.0, 0.007, 0.0002)},
    {3250, BasicLight(1.0, 0.0014, 0.000007)}};

class Light
{
public:
    explicit Light() : enabled(true) {}

    bool enabled;

    BasicLight basic_clq; // constant,linear,quadratic

    QVector3D ambient;
    QVector3D diffuse;
    QVector3D specular;

    // 检查光源是否启用
    bool isEnabled() const { return enabled; }

    // set和get函数
    void setEnabled(bool e) { enabled = e; }
    bool getEnabled() const { return enabled; }

    void setBasic_clq(const BasicLight &bl) { basic_clq = bl; }
    BasicLight getBasic_clq() const { return basic_clq; }

    void setAmbient(const QVector3D &a) { ambient = a; }
    QVector3D getAmbient() const { return ambient; }

    void setDiffuse(const QVector3D &d) { diffuse = d; }
    QVector3D getDiffuse() const { return diffuse; }

    void setSpecular(const QVector3D &s) { specular = s; }
    QVector3D getSpecular() const { return specular; }
};

class Direction_Light : public Light
{
public:
    QVector3D LightDirection;

    // 构造函数
    Direction_Light() {}

    // set和get函数
    void setLightDirection(const QVector3D &ld) { LightDirection = ld; }
    QVector3D getLightDirection() const { return LightDirection; }
};

class Point_Light : public Light
{
public:
    QVector3D LightPosition;
    QVector3D LightDirection;

    // 构造函数
    Point_Light() {}

    // set和get函数
    void setLightPosition(const QVector3D &lp) { LightPosition = lp; }
    QVector3D getLightPosition() const { return LightPosition; }

    void setLightDirection(const QVector3D &ld) { LightDirection = ld; }
    QVector3D getLightDirection() const { return LightDirection; }
};

class Spot_Light : public Light
{
public:
    QVector3D LightPosition;
    QVector3D LightDirection;
    float cutOff;
    float outerCutOff;

    // 构造函数
    Spot_Light() {}

    // set和get函数
    void setLightPosition(const QVector3D &lp) { LightPosition = lp; }
    QVector3D getLightPosition() const { return LightPosition; }

    void setLightDirection(const QVector3D &ld) { LightDirection = ld; }
    QVector3D getLightDirection() const { return LightDirection; }

    void setCutOff(float co) { cutOff = co; }
    float getCutOff() const { return cutOff; }

    void setOuterCutOff(float oco) { outerCutOff = oco; }
    float getOuterCutOff() const { return outerCutOff; }
};