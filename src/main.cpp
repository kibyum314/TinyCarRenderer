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

bool insideScreen(const vec& p, int w, int h){

    int x = round(p.x);
    int y = round(p.y);

    return (0 <= x && x < w && 0 <= y && y < h);
}

bool clipLine(vec& a, vec& b, int w, int h){

    if((insideScreen(a, w, h)) && (insideScreen(b, w, h))){

        return true;

    }

    if(a.x == b.x && (a.x < 0 || a.x >= w)){

        return false;

    }

    if(a.x == b.x && a.y >= h && (b.y < h && b.y >= 0)){

        a.y = h -1;
        return true;

    }

    if(a.x == b.x && a.y < 0 && b.y >= h){

        a.y = 0;
        b.y = h - 1;

        return true;

    }

    if(a.x == b.x && b.y < 0 && a.y >= h){

    b.y = 0;
    a.y = h - 1;
    return true;

    }

    if(a.x == b.x && a.y < 0 && (b.y < h && b.y >= 0)){

        a.y = 0;
        return true;

    }

    if(a.x == b.x && b.y >= h && (a.y < h && a.y >= 0)){

        b.y = h -1;
        return true;

    }
    
    if(a.x == b.x && b.y < 0 && (a.y < h && a.y >= 0)){

        b.y = 0;
        return true;

    }

    if(a.y == b.y && (a.y < 0 || a.y >= h)){

        return false;

    }

    if(a.y == b.y && a.x < 0 && b.x >= w){

    a.x = 0;
    b.x = w - 1;
    return true;

    }

    if(a.y == b.y && a.x >= w && b.x < 0){

        b.x = 0;
        a.x = w - 1;
        return true;

    }

    if((insideScreen(a, w, h)) && !(insideScreen(b, w, h))){

        float m = (b.y - a.y) / (b.x - a.x);
        float yint = a.y - m * a.x;

        if(b.x < 0) {b.x = 0; b.y = yint;}
        if(b.x >= w) {b.x = w - 1; b.y = m * (w - 1) + yint;}
        if(b.y < 0) {b.x = -yint / m; b.y = 0;}
        if(b.y >= h) {b.x = ((h-1) - yint) / m; b.y = h - 1;}

        return true;
    }
    
    if(!(insideScreen(a, w, h)) && (insideScreen(b, w, h))){

        float m = (b.y - a.y) / (b.x - a.x);
        float yint = a.y - m * a.x;

        if(a.x < 0) {a.x = 0; a.y = yint; }
        if(a.x >= w) {a.x = w - 1; a.y = m * (w - 1) + yint;}
        if(a.y < 0) {a.x = -yint / m; a.y = 0;}
        if(a.y >= h) {a.x = ((h-1) - yint) / m; a.y = h - 1;}

        return true;

    
    }

    if(!(insideScreen(a, w, h)) && !(insideScreen(b, w, h))){

        if(a.x < 0 && b.x < 0) return false;      
        if(a.x >= w && b.x >= w) return false;    
        if(a.y < 0 && b.y < 0) return false;      
        if(a.y >= h && b.y >= h) return false;    

        float m = (b.y - a.y) / (b.x - a.x);
        float yint = a.y - m * a.x;

        if(a.x < 0) {a.x = 0; a.y = yint; }
        if(a.x >= w) {a.x = w - 1; a.y = m * (w - 1) + yint;}
        if(a.y < 0) {a.x = -yint / m; a.y = 0;}
        if(a.y >= h) {a.x = ((h-1) - yint) / m; a.y = h - 1;}
        if(b.x < 0) {b.x = 0; b.y = yint;}
        if(b.x >= w) {b.x = w - 1; b.y = m * (w - 1) + yint;}
        if(b.y < 0) {b.x = -yint / m; b.y = 0;}
        if(b.y >= h) {b.x = ((h-1) - yint) / m; b.y = h - 1;}

        return true;
    
    }

        return false;
    
}

void drawLine(uint32_t* v, const int& w, const int& h,const vec& a, const vec& b, const uint32_t& color){
    
    vec aClip = a;
    vec bClip = b;
    if(clipLine(aClip, bClip, w, h)){
        if(!(aClip == bClip)){
            vec d = bClip - aClip;
        
            float s = max(abs(d.x), abs(d.y));

            vec step = d / s;

            vec c = aClip;
            
            for(int i =0; i <= s; ++i){
                    putPixel(

                        v,
                        w,
                        h,
                        round(c.x),
                        round(c.y),
                        color

                    );
                }
                c += step;

            }
        else{
            putPixel(v, w, h, round(aClip.x), round(aClip.y), color);
        }
    }
    else{
        cout << "Line clipped out" << endl;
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

vec rotate(const vec& p, const float& angle) {

    constexpr float PI = 3.14159265358979323846f;

    float radians = angle * PI / 180.0f;

    vec v;

    v.x = p.x * cos(radians) - p.y * sin(radians);
    v.y = p.x * sin(radians) + p.y * cos(radians);

    return v;
}

vec rotateAround(const vec& p, const vec& pivot, const float& angle){

    vec v = p - pivot;
    vec v_f = rotate(v, angle);
    v_f += pivot;
    return v_f;
    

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
                        vec A = {400.0f, 100.0f};
                        vec B = {150.0f, 500.0f};
                        vec C = {650.0f, 500.0f};
                        vec pvt = {(400.0f + 150.0f + 650.0f)/3.0f, (100.0f +500.0f + 500.0f)/3.0f };
                        vec A_r = rotateAround(A, pvt, 45);
                        vec B_r = rotateAround(B, pvt, 45);
                        vec C_r = rotateAround(C, pvt, 45);
                        drawLine(frameBuffer.data(), width, height, A_r , B_r, 0xFF0000F);
                        drawLine(frameBuffer.data(), width, height, B_r, C_r, 0xFF0000FF);
                        drawLine(frameBuffer.data(), width, height, C_r, A_r , 0xFF0000FF);
                        fillTriangle(frameBuffer.data(),width,height, A_r , B_r, C_r, 0xFF0000FF);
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