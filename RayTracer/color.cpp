#include "color.hpp"

RT::Color::Color(double red, double green,double blue) : r(red),g(green), b(blue) {}

RT::Color RT::operator+(const Color& a, const Color& b){

    double red   = a.r + b.r;
    double green = a.g + b.g;
    double blue  = a.b + b.b;

    return Color{ red, green, blue};
    
}

RT::Color& RT::Color::operator+=(const Color& other){
    (*this) = (*this) + other;
    return (*this);
}

RT::Color RT::operator*(const Color& col, double intensity){
    return Color(col.r * intensity, col.g * intensity, col.b * intensity);
}

RT::Color RT::operator*( double intensity, const Color& col){
    return col * intensity;
}

RT::Color& RT::Color::operator*=(double intensity){
    r *= intensity;
    g *= intensity;
    b *= intensity;

   return *this;
}