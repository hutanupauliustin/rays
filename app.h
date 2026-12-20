#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include "./RayTracer/image.hpp"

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
    //in instance of the image class to store the image
    image m_image;

    bool isRunning;
    SDL_Window *pWindow;
    SDL_Renderer *pRenderer;
};

#endif