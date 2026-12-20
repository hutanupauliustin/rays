#ifndef SCENE_HPP
#define SCENE_HPP

#include <vector>
#include <SDL2/SDL.h>
#include "image.hpp"

namespace RT{
    
    class Scene{
    public:
        Scene();

        //function to perform the rendering
        bool Render(image &outputImage);

    private:
    private:
    };
}


#endif