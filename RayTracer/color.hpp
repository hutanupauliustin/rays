#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>
//#include <string_view> -- used in fromName -- replaced by namespace Colors

namespace RT{

    struct Color{

        //constructors
        constexpr Color() = default;
        constexpr Color(double red, double green, double blue) : r(red), g(green), b(blue) {}
        

        constexpr Color(const Color&) = default;
        constexpr Color& operator=(const Color&) = default;

        constexpr Color(Color&&) = default;
        constexpr Color& operator=(Color&&) = default;

        //deconstructor
        ~Color() = default;

        //+= operator must be a member function
        constexpr Color& operator+= (const Color& other)        { r += other.r; g += other.g; b += other.b; return (*this);}
        constexpr Color& operator*= (const double intensity)    { r *= intensity; g *= intensity; b *= intensity; return *this;}

        double r = 0.0 ,g = 0.0 ,b = 0.0;

        //only used for constructors
        static constexpr Color fromBytes(std::uint8_t red, std::uint8_t green, std::uint8_t blue){ return Color( static_cast<double>(red) / 255.0, static_cast<double>(green) / 255.0, static_cast<double>(blue) / 255.0);}
        //static Color fromName(std::string_view colorName);
    };

    constexpr Color  operator+ (const Color& a,const Color& b)     { double red   = a.r + b.r; double green = a.g + b.g; double blue  = a.b + b.b; return Color{ red, green, blue};}
    constexpr Color  operator* (double intensity,const Color& col) { return Color(col.r * intensity, col.g * intensity, col.b * intensity);}
    constexpr Color  operator* (const Color& col,double intensity) { return intensity * col;}


 namespace ColorNames {

    inline constexpr RT::Color Red       {1.00, 0.00, 0.00};
    inline constexpr RT::Color Green     {0.00, 1.00, 0.00};
    inline constexpr RT::Color Blue      {0.00, 0.00, 1.00};
    inline constexpr RT::Color White     {1.00, 1.00, 1.00};
    inline constexpr RT::Color Black     {0.00, 0.00, 0.00};
    inline constexpr RT::Color Yellow    {1.00, 1.00, 0.00};
    inline constexpr RT::Color Cyan      {0.00, 1.00, 1.00};
    inline constexpr RT::Color Magenta   {1.00, 0.00, 1.00};
    inline constexpr RT::Color Gray      {0.50, 0.50, 0.50};
    inline constexpr RT::Color LightGray {0.75, 0.75, 0.75};
    inline constexpr RT::Color DarkGray  {0.25, 0.25, 0.25};
    inline constexpr RT::Color Orange    {1.00, 0.50, 0.00};
    inline constexpr RT::Color Purple    {0.50, 0.00, 0.50};
    inline constexpr RT::Color Pink      {1.00, 0.75, 0.80};
    inline constexpr RT::Color Brown     {0.60, 0.30, 0.10};
    inline constexpr RT::Color Lime      {0.50, 1.00, 0.00};
    inline constexpr RT::Color Teal      {0.00, 0.50, 0.50};
    inline constexpr RT::Color Navy      {0.00, 0.00, 0.50};
    inline constexpr RT::Color Olive     {0.50, 0.50, 0.00};
    inline constexpr RT::Color Maroon    {0.50, 0.00, 0.00};
    inline constexpr RT::Color Gold      {1.00, 0.84, 0.00};
    inline constexpr RT::Color Silver    {0.75, 0.75, 0.75};
    inline constexpr RT::Color SkyBlue   {0.53, 0.81, 0.92};
    inline constexpr RT::Color Coral     {1.00, 0.50, 0.31};
    inline constexpr RT::Color Indigo    {0.29, 0.00, 0.51};
    inline constexpr RT::Color Violet    {0.93, 0.51, 0.93};
 }
}

#endif