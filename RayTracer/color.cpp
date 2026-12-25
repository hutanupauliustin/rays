#include "color.hpp"
#include <unordered_map>

/*
RT::Color RT::Color::fromName(std::string_view colorName){
    
    //static variable isnt constructed and deconstructed on the stack frame of every function call of fromName
    static const std::unordered_map<std::string_view, Color> palette = {
        {"red",       Color(1.00, 0.00, 0.00)},
        {"green",     Color(0.00, 1.00, 0.00)},
        {"blue",      Color(0.00, 0.00, 1.00)},
        {"white",     Color(1.00, 1.00, 1.00)},
        {"black",     Color(0.00, 0.00, 0.00)},
        {"yellow",    Color(1.00, 1.00, 0.00)},
        {"cyan",      Color(0.00, 1.00, 1.00)},
        {"magenta",   Color(1.00, 0.00, 1.00)},
        {"gray",      Color(0.50, 0.50, 0.50)},
        {"lightgray", Color(0.75, 0.75, 0.75)},
        {"darkgray",  Color(0.25, 0.25, 0.25)},
        {"orange",    Color(1.00, 0.50, 0.00)},
        {"purple",    Color(0.50, 0.00, 0.50)},
        {"pink",      Color(1.00, 0.75, 0.80)},
        {"brown",     Color(0.60, 0.30, 0.10)},
        {"lime",      Color(0.50, 1.00, 0.00)},
        {"teal",      Color(0.00, 0.50, 0.50)},
        {"navy",      Color(0.00, 0.00, 0.50)},
        {"olive",     Color(0.50, 0.50, 0.00)},
        {"maroon",    Color(0.50, 0.00, 0.00)},
        {"gold",      Color(1.00, 0.84, 0.00)},
        {"silver",    Color(0.75, 0.75, 0.75)},
        {"skyblue",   Color(0.53, 0.81, 0.92)},
        {"coral",     Color(1.00, 0.50, 0.31)},
        {"indigo",    Color(0.29, 0.00, 0.51)},
        {"violet",    Color(0.93, 0.51, 0.93)}
    };

    if( auto it = palette.find(colorName); it != palette.end())
        return it->second;

    return Color(0.0,0.0,0.0);

}*/