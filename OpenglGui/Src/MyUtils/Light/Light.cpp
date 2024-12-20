#include "Light.h"
#include <QDebug>
void BasicLight::print( ) const
{
    qDebug( ) << "Constant: " << constant << ", Linear: " << linear << ", Quadratic: " << quadratic;
}

bool Light::isEnabled( ) const
{
    return enabled;
}

void Light::print_info( )
{
    qDebug( ) << name << " info is\n";
    basic_clq.print( );
}

void Direction_Light::print( )
{
    qDebug( ) << "Direction_Light::print()";
    print_info( );
    qDebug( ) << "LightDirection: " << LightDirection;
}
void Point_Light::print( )
{
    qDebug( ) << "Point_Light::print()";
    print_info( );
    qDebug( ) << "LightPosition: " << LightPosition;
    qDebug( ) << "LightDirection: " << LightDirection;
}

void Spot_Light::print( )
{
    qDebug( ) << "Spot_Light::print()";
    print_info( );
    qDebug( ) << "LightPosition: " << LightPosition;
    qDebug( ) << "LightDirection: " << LightDirection;
    qDebug( ) << "LightDirection: " << LightDirection;
    qDebug( ) << "cutOff: " << cutOff << "outerCutOff: " << outerCutOff;
}
