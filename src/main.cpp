#include <iostream>
#include <SDL3/SDL.h>
//#include <SDL3/SDL_main.h>
using namespace std;


int main(int argc, char *argv[]){

if (SDL_Init(SDL_INIT_VIDEO)){

    SDL_Window *win = nullptr;


    int width = 800;
    int height = 600;

    bool stop = false;

    win = SDL_CreateWindow("U-ha-ha-ha", width, height,  0x00000020);

    if(win != nullptr){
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
        }

        SDL_DestroyWindow(win);

    }
    else{
        cout << SDL_GetError() << endl;
    }

        SDL_Quit();
}
else{
    cout << SDL_GetError() << endl;
}

return 0;

}