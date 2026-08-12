#include <iostream>
#include <cmath>
#include <vector>
#include <SDL3/SDL.h>
using namespace std;

void putPixel(uint32_t* v, const int& w, const int& h,const int& x, const int& y, const uint32_t& color){

    if(x >= 0 && y>= 0 && x < w && y < h){
        v[x + y * w] = color;
    }
    else{
        cout << "Invalid index" << endl;
    }

}

void drawLine(uint32_t* v, const int& w, const int& h,const int& xS, const int& yS, const int& xE, const int& yE, const uint32_t& color){

    int dx = xE - xS;
    int dy = yE - yS;

    int steps = max(abs(dx), abs(dy));

    float xStep = static_cast<float>(dx) / steps;
    float yStep = static_cast<float>(dy) / steps;

    float x = xS;
    float y = yS;

    for (int i = 0; i <= steps; i++)
    {
        putPixel(
            v,
            w,
            h,
            static_cast<int>(round(x)),
            static_cast<int>(round(y)),
            color
        );

        x += xStep;
        y += yStep;
    }
}

void clearBuffer(uint32_t* v,const int& w,const int& h, uint32_t color){

    if(v){
        int i = 0;
        while(i < w * h){
            v[i] = color;
            ++i;
        }
    }

}

int main(int argc, char *argv[]){

    if (SDL_Init(SDL_INIT_VIDEO)){

        SDL_Window *win = nullptr;


        int width = 800;
        int height = 600;


        vector<uint32_t> frameBuffer(width * height);


        int x = 400;
        int y = 300;

        putPixel(frameBuffer.data(), width, height, x, y, 123);

        bool stop = false;

        win = SDL_CreateWindow("U-ha-ha-ha", width, height,  0x00000020);

        if(win){

            SDL_Renderer* renderer = SDL_CreateRenderer(win, nullptr);

            if(renderer){

                SDL_Texture* texture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA8888,
                SDL_TEXTUREACCESS_STREAMING,
                width,
                height
                );

                if(texture){

                    while(!stop){

                        SDL_Event event;

                        while(SDL_PollEvent(&event)){

                            switch(event.type){

                                case SDL_EVENT_QUIT:
                                    stop = true;
                                    break;
                                case SDL_EVENT_KEY_DOWN:
                                    if(event.key.key == SDLK_ESCAPE){
                                        stop = true;
                                        break;
                                    }
                            }

                        }
                        drawLine(frameBuffer.data(), width, height, 50, 100, 749, 101, 0xFF0000FF);
                        SDL_UpdateTexture(
                        texture,
                        nullptr,
                        frameBuffer.data(),
                        width * sizeof(uint32_t)
                        );
                        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
                        SDL_RenderPresent(renderer);

                    }
                    SDL_DestroyTexture(texture);
                }
                SDL_DestroyRenderer(renderer);   
            }
            SDL_DestroyWindow(win);  
        }
        else{
        cout << SDL_GetError() << endl;
        }
    }
    SDL_Quit();

return 0;

}