#ifndef SCENE_HPP
#define SCENE_HPP

#include <vector>
#include <SDL2/SDL.h>
#include "image.hpp"
#include "camera.hpp"
#include "objectsphere.hpp"

namespace RT{
    
    class Scene{
    public:
        Scene();

        //function to perform the rendering
        bool Render(image &outputImage);

    //private functions
    private:

    //private members
    private:

        //the camera
        RT::Camera m_camera;

        // a unit sphere for testing

        RT::ObjSphere m_testsphere;

    };
}


#endif