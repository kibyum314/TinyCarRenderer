#include <iostream>
#include <cmath>
#include <vector>
#include <SDL3/SDL.h>
#include <algorithm>
using namespace std;

struct vec
{
    float x;
    float y;

    vec operator+(const vec& other) const{
        return {x +other.x, y + other.y};
    };
    vec operator-(const vec& other) const{
        return {x - other.x, y - other.y};
    };
    vec operator*(float s) const{
        return {x * s, y * s};
    };
    vec operator/(float s) const
    {
        return {x / s, y / s};
    };



    vec operator+=(const vec& other)
    {
        x += other.x;
        y += other.y;
        return *this;
    };
    vec& operator-=(const vec& other)
    {
        x -= other.x;
        y -= other.y;
        return *this;
    };
   vec& operator*=(const vec& other)
    {
        x *= other.x;
        y *= other.y;
        return *this;
    }



    vec& operator/=(const vec& other)
    {
        x /= other.x;
        y /= other.y;
        return *this;
    }
        vec& operator+=(float s)
    {
        x += s;
        y += s;
        return *this;
    }
    vec& operator-=(float s)
    {
        x -= s;
        y -= s;
        return *this;
    }
    vec& operator*=(float s)
    {
        x *= s;
        y *= s;
        return *this;
    }
    vec& operator/=(float s)
    {
        x /= s;
        y /= s;
        return *this;
    }



    float magnitude() const
    {
        return sqrt(x * x + y * y);
    }
    vec normalized() const
    {
        return *this / magnitude();
    }
    float dot(const vec& other) const
    {
        return x * other.x + y * other.y;
    }
    bool operator==(const vec& other) const
    {
        return x == other.x && y == other.y;
    }
};

void putPixel(uint32_t* v, const int& w, const int& h,const int& x, const int& y, const uint32_t& color){

    if(x >= 0 && y>= 0 && x < w && y < h){
        v[x + y * w] = color;
    }
    else{
        cout << "Invalid index" << endl;
    }

}

void drawLine(uint32_t* v, const int& w, const int& h,const vec& a, const vec& b, const uint32_t& color){

    if(!(a == b)){
        vec d = b - a;
     
        float s = max(abs(d.x), abs(d.y));

        vec step = d / s;

        vec c = a;
        

        for(int i =0; i <= s; ++i){

            putPixel(

                v,
                w,
                h,
                round(c.x),
                round(c.y),
                color

            );

            c += step;

        }
    }
    else{
        putPixel(v, w, h, round(a.x), round(a.y), color);
    }
    
}

float edge(const vec& a, const vec& b, const vec& p){
        
    vec ap = p - a;
    vec ab = b - a;

    return ab.x * ap.y - ab.y * ap.x;

}

bool insideTriangle(const vec& a, const vec& b, const vec& c, const vec& p){

    float A = edge(a, b, p);
    float B = edge(b, c, p);
    float C = edge(c, a, p);

    bool hasNeg = (A < 0) || (B < 0) || (C < 0);
    bool hasPos = (A > 0) || (B > 0) || (C > 0);
    return !(hasNeg && hasPos);
       

}

float *minMax(const int& w, const int& h, const vec& a, const vec& b, const vec& c){

    float arrX[3] = {a.x, b.x, c.x};

    float minX = arrX[0];
    for(int i = 1; i <3; ++i){
        if(minX > arrX[i]){
            minX = arrX[i];
        }
    }

    float maxX = arrX[0];
    for(int i = 1; i <3; ++i){
        if(maxX < arrX[i]){
            maxX = arrX[i];
        }
    }

    float arrY[3] = {a.y, b.y, c.y};

    float minY = arrY[0];
    for(int i = 1; i <3; ++i){
        if(minY > arrY[i]){
            minY = arrY[i];
        }
    }

    float maxY = arrY[0];
    for(int i = 1; i <3; ++i){
        if(maxY < arrY[i]){
            maxY = arrY[i];
        }
    }

    minX = max(minX, 0.0f);
    minY = max(minY, 0.0f);

    maxX = min(maxX, static_cast<float>(w - 1));
    maxY = min(maxY, static_cast<float>(h - 1));

    float *minMax = new float[4]{minX, minY, maxX, maxY};

    return minMax;
   

    
}

void fillTriangle(uint32_t* v, int w,int h, const vec& a, const vec& b, const vec& c, uint32_t color){

    float* arr = minMax(w, h, a, b, c);

    int xMin = static_cast<int>(arr[0]);
    int xMax = static_cast<int>(arr[2]);
    int yMin = static_cast<int>(arr[1]);
    int yMax = static_cast<int>(arr[3]);

    for(int y = yMin; y <= yMax; ++y){
        for(int x = xMin; x <= xMax; ++x){

            vec veccy{
                static_cast<float>(x),
                static_cast<float>(y)
            };

            if(insideTriangle(a, b, c, veccy)){
                putPixel(v, w, h, x, y, color);
            }
        }
    }

    delete[] arr;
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
                        fillTriangle(
    frameBuffer.data(),
    width,
    height,
    vec{-100.0f, 100.0f},
    vec{300.0f, 500.0f},
    vec{700.0f, 200.0f},
    0xFF0000FF
);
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