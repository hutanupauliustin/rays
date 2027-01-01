#ifndef SCENE_HPP
#define SCENE_HPP

#include <vector>
#include <SDL2/SDL.h>
#include <memory>
#include "image.hpp"
#include "camera.hpp"
#include "./Primitives/objectsphere.hpp"
#include "./Lights/pointlight.hpp"
#include "./Primitives/objplane.hpp"
#include "color.hpp"

namespace RT{
    
    class Scene{
    public:
        Scene();

        //function to perform the rendering
        bool Render(image &outputImage);

        void Update(double t);

    //private functions
    private:

    //private members
    private: 

        //the camera
        RT::Camera m_camera;

        // the list of objects in the scene
        std::vector<std::shared_ptr<RT::ObjectBase>>  m_objectList;

        // the list of lights in the scene
        std::vector<std::shared_ptr<RT::LightBase>>  m_lightList;

    };
}


#endif