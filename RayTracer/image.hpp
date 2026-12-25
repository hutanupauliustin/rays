#ifndef IMAGE_H
#define IMAGE_H

#include <string>
#include <vector>
#include <SDL2/SDL.h>
#include "color.hpp"

class image{

public:
    image();
    ~image();

    void Initialize(const int xSize, const int ySize, SDL_Renderer *pRenderer);

    void Display();

    int GetXSize();
    int GetYSize();

    RT::Color& ColorAt(int x, int y);
    const RT::Color& ColorAt(int x, int y) const;

    void ComputeMaxColorValues();
    

private:

    //arrays to store image data
    std::vector<RT::Color> m_colorChannel;

    // dimensions of the image
    int m_xSize, m_ySize;

    SDL_Renderer *m_pRenderer;
    SDL_Texture *m_pTexture;
    double maxRed = 1.0, maxGreen = 1.0, maxBlue = 1.0, maxOverall = 1.0;

private:
    Uint32 ConvertColor(const RT::Color&);
    
    void InitTexture();

    
};


#endif