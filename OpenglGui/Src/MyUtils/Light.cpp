#include "Light.h"
#include <QDebug>

QMap<int, BasicLight> BasicLight_Map = {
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
void BasicLight::print() const
{
    qDebug() << "Constant: " << constant << ", Linear: " << linear << ", Quadratic: " << quadratic;
}

bool Light::isEnabled() const
{
    return enabled;
}

void Light::print_info()
{
    qDebug() << "Lightname is" << name;
    basic_clq.print();
    qDebug() << "ambient: " << ambient << "diffuse: " << diffuse << "specular: " << specular;
}

void Direction_Light::print()
{
    qDebug() << "Direction_Light::print()";
    print_info();
    qDebug() << "direction: " << direction;
}
void Point_Light::print()
{
    qDebug() << "Point_Light::print()";
    print_info();
    qDebug() << "position: " << position;
    qDebug() << "direction: " << direction;
}

void Spot_Light::print()
{
    qDebug() << "\nSpot_Light::print()";
    print_info();
    qDebug() << "position: " << position;
    qDebug() << "direction: " << direction;
    qDebug() << "cutOff: " << cutOff << "outerCutOff: " << outerCutOff;
}
