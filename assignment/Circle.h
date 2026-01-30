#pragma once

class Circle
{
    public:
    Circle() = delete;
    Circle(float radius);
    float Circumference() const;
    float Area() const;

    private:
    float m_radius;

};
