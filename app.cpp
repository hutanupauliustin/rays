#include "app.h"
#include "./RayTracer/qbLinAlg/qbVector.h"
#include <iostream>

// Constructor
App::App(){

    isRunning = true;
    pWindow = NULL;
    pRenderer = NULL;
}

bool App::OnInit(){

    if( SDL_Init(SDL_INIT_EVERYTHING) < 0 )
        return false;

    pWindow = SDL_CreateWindow("SPER SA MEARGA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN);

    if(pWindow != NULL){
        pRenderer = SDL_CreateRenderer(pWindow, -1, 0);
        //initialize the image instance
        m_image.Initialize(1280, 720, pRenderer);

        //set the background color to white

        SDL_SetRenderDrawColor( pRenderer, 255, 255, 255, 255);
        SDL_RenderClear(pRenderer);

        //render the scene
        m_scene.Render(m_image);

        //display the image
        m_image.Display();

        // show the result
        SDL_RenderPresent(pRenderer);
    
    }
    else
        return false;

    return true;
}

int App::OnExecute(){
    SDL_Event event;
    if(OnInit() == false)
        return -1;

    while(isRunning){
        while( SDL_PollEvent(&event) != 0)
            OnEvent(&event);
        
        OnLoop();
        OnRender();
        
    }
    return 0;
}

void App::OnEvent(SDL_Event *event){
    if(event->type == SDL_QUIT)
        isRunning = false; 
}

void App::OnLoop(){

}

void App::OnRender(){
   /* //background colour white
    SDL_SetRenderDrawColor(pRenderer, 255,255,255,255);
    SDL_RenderClear(pRenderer);

    //render the scene
    m_scene.Render(m_image);

    //display the image
    m_image.Display();

    //show the result
    SDL_RenderPresent(pRenderer); */
}

void App::OnExit(){

    //clean up stuff
    SDL_DestroyRenderer(pRenderer);
    SDL_DestroyWindow(pWindow);
    pWindow = NULL;
    SDL_Quit();
}

// PRIVATE FUNCTIONS

void App::PrintVector(const qbVector<double> &inputVector){

    int nRows = inputVector.GetNumDims();
    for(int row = 0; row< nRows; ++row){
        std::cout<< std::fixed<< std::setprecision(3) << inputVector.GetElement(row) <<std::endl;
    }
}