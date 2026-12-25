#include "image.hpp"
#include <algorithm>

image::image(){
    m_xSize = 0;
    m_ySize = 0;
    m_pTexture = NULL;
}

image::~image(){
    if(m_pTexture != NULL)
        SDL_DestroyTexture(m_pTexture);

}

void image::Initialize(const int xSize, const int ySize, SDL_Renderer *pRenderer){
    
    //resize the image array
    m_colorChannel.resize(xSize * ySize);

    // store the dimensions
    m_xSize = xSize;
    m_ySize = ySize;

    //store the pointer to the renderer
    m_pRenderer = pRenderer;

    //initialize the texture
    InitTexture();
}


RT::Color& image::ColorAt(int x, int y){
   return this->m_colorChannel.at(y * m_xSize + x);
}

const RT::Color& image::ColorAt(int x, int y) const{
   return this->m_colorChannel.at(y * m_xSize + x);
}

void image::Display(){

    //first compute the maximul values in order to scale the color range to contrast brightness
    ComputeMaxColorValues();

    //allocate memory for a pixel buffer
    Uint32 *tempPixels = new Uint32[m_xSize * m_ySize];

    //clear the pixel buffer
    memset(tempPixels, 0, m_xSize * m_ySize *sizeof(Uint32));

    for(int x = 0; x < m_xSize; ++x)
        for(int y = 0; y < m_ySize ;++y){
            tempPixels[ (y*m_xSize) + x ] = ConvertColor(this->ColorAt(x,y));
        }
    SDL_UpdateTexture(m_pTexture, NULL, tempPixels, m_xSize * sizeof(Uint32));

    //delete the pixel buffer
    delete[] tempPixels;

    //copy the texture to the renderer
    SDL_Rect srcRect, bounds;

    srcRect.x = 0;
    srcRect.y = 0;
    srcRect.w = m_xSize;
    srcRect.h = m_ySize;
    bounds = srcRect;
    SDL_RenderCopy(m_pRenderer, m_pTexture, &srcRect, &bounds );
}

void image::InitTexture(){
    if (m_pTexture != NULL)
        SDL_DestroyTexture(m_pTexture);

    m_pTexture = SDL_CreateTexture(m_pRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, m_xSize, m_ySize);
}
    //function to convert colors to uint32
Uint32 image::ConvertColor(const RT::Color& color){

    const double scale = (maxOverall > 0.0) ? (1.0 / maxOverall) :  1.0;

    unsigned char r = static_cast<Uint32>(std::clamp(color.r * scale, 0.0, 1.0) * 255.0 + 0.5);
    unsigned char g = static_cast<Uint32>(std::clamp(color.g * scale, 0.0, 1.0) * 255.0 + 0.5);
    unsigned char b = static_cast<Uint32>(std::clamp(color.b * scale, 0.0, 1.0) * 255.0 + 0.5);

    Uint32 pixelColor = (255u << 24) | (r << 16) | (g << 8) | b;
	
	return pixelColor;

}

void image::ComputeMaxColorValues(){

    maxRed = maxBlue = maxGreen = 0.0;

    for( auto c : m_colorChannel){
        maxRed      = std::max(maxRed   , c.r);
        maxBlue     = std::max(maxGreen , c.g);
        maxGreen    = std::max(maxBlue  , c.b);
    }

    maxOverall = std::max({maxRed, maxGreen, maxBlue});

}

int image::GetXSize(){
    return m_xSize;
}

int image::GetYSize(){
    return m_ySize;
}

