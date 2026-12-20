#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include "./RayTracer/image.hpp"
#include "./RayTracer/scene.hpp"
#include "./RayTracer/camera.hpp"

class App{
public:
    App();

    int  OnExecute();
    bool OnInit();
    void OnEvent(SDL_Event *event);
    void OnLoop();
    void OnRender();
    void OnExit();
private:

    void PrintVector( const qbVector<double> &inputVector);

    //in instance of the image class to store the image
    image m_image;

    //an instance of the scene class
    RT::Scene m_scene;

    bool isRunning;
    SDL_Window *pWindow;
    SDL_Renderer *pRenderer;
};

#endif