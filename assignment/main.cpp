#include "Circle.h"
#include "Cylinder.h"
#include <iostream>

int main(void)
{
    float circle_radius = 4.0;
    float cylinder_radius = 2.0;
    float cylinder_height = 5.0;
    Circle circle(circle_radius);
    Cylinder cylinder(cylinder_radius, cylinder_height);

    std::cout << "circle_radius = " << circle_radius << std::endl;
    std::cout << "circle circumfere = " << circle.Circumference() << std::endl;
    std::cout << "circle area = " << circle.Area() << std::endl;
    std::cout << std::endl;
    std::cout << "cylinder_radius = " << cylinder_radius << std::endl;
    std::cout << "cylinder_height = " << cylinder_height << std::endl;
    std::cout << "cylinder area = " << cylinder.Area() << std::endl;
    std::cout << "cylinder volume = " << cylinder.Volume() << std::endl;

}