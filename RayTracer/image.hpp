#ifndef IMAGE_H
#define IMAGE_H

#include <string>
#include <vector>
#include <SDL2/SDL.h>

class image{

public:
    image();
    ~image();

    void Initialize(const int xSize, const int ySize, SDL_Renderer *pRenderer);

    // double colors are probably not needed, maybe work on a color class
    void SetPixel(const int x, const int y, const double red, const double green, const double blue);

    void Display();

    int GetXSize();
    int GetYSize();

private:

    //arrays to store image data
    std::vector<std::vector<double>> m_rChannel;
    std::vector<std::vector<double>> m_gChannel;
    std::vector<std::vector<double>> m_bChannel;

    // dimensions of the image
    int m_xSize, m_ySize;

    SDL_Renderer *m_pRenderer;
    SDL_Texture *m_pTexture;

private:
    Uint32 ConvertColor( const double red, const double green, const double blue);
    
    void InitTexture();

    
};


#endif