#pragma once

#include "Circle.h"

class Cylinder
{
    public:
    Cylinder() = delete;
    Cylinder(float radius, float height);
    float Area() const;
    float Volume() const;

    private:
    float m_height;
    Circle m_bottom;

};