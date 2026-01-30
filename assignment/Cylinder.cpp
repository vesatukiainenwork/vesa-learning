#include "Cylinder.h"

Cylinder::Cylinder(float radius, float height) :
m_bottom(radius),
m_height(height)
{

}

float Cylinder::Area() const
{
    return 2.0*m_bottom.Area() + m_bottom.Circumference()*m_height;
}

float Cylinder::Volume() const
{
    return m_bottom.Area()*m_height;
}