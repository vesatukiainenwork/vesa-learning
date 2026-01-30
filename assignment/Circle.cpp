#include "Circle.h"
#include <numbers>
#include "Constants.h"

Circle::Circle(float radius) : m_radius(radius)
{

}

float Circle::Circumference() const
{
    //return std::numbers::2.0*pi_v*m_radius;
    return 2.0*PI*m_radius;
}

float Circle::Area() const
{
    return PI*m_radius*m_radius;
}