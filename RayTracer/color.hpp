#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>

namespace RT{

    struct Color{

        //constructors
        Color() = default;
        Color(double red, double green, double blue);
        

        Color(const Color&) = default;
        Color& operator=(const Color&) = default;

        Color(Color&&) = default;
        Color& operator=(Color&&) = default;

        //deconstructor
        ~Color() = default;

        //+= operator must be a member function
        Color& operator+=(const Color&);
        Color& operator*=(double);

        double r = 0.0 ,g = 0.0 ,b = 0.0;

        //only used for constructors
        static inline Color fromBytes(std::uint8_t red, std::uint8_t green, std::uint8_t blue){ return Color( static_cast<double>(red) / 255.0, static_cast<double>(green) / 255.0, static_cast<double>(blue) / 255.0);}
    };

    Color operator+ (const Color&,const Color&);
    Color operator* (double,const Color&);
    Color operator* (const Color&,double);

    

}

#endif