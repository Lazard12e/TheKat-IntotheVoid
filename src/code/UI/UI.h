#pragma once
#include "../../include/SDL2/SDL_rect.h"
#include "../../include/SDL2/SDL_render.h"
#include "../../include/SDL2/SDL_video.h"
#include "../../include/SDL2/SDL_FontCache.h"
#include <cmath>
#include <cstdio>
#include <string>
#include "../../assets/download/assets.h"
#include "../../scenes/arcade/arcade.h"
#include "../Player/player.h"

enum class ToSCENES {
    MENU, ARCADE
};

class UI {
    private:
        static FC_Font* fontState;
        static FC_Font* fontPoints;
        static FC_Font* fontMultp;
        static FC_Font* fontBullets;
    public:
        std::string score = "000.000.000";

        static std::string playerStatus;

        static int sauce;
        static float saucePos;

        static float sauceAnimTime;

        static float multPos;
        static float multpAnimTime;

        static float pauseAnimTime;
        static int pauseFrame;

        static float durAloyCounter;
        static float aloyPos;
        static float aloyAnimTime;
        static int aloyFrame;

        static float statusAnimTime;

        static float timeleftdt;
        static bool eatedFrame;
        static float opacityflash;
        static float negativeflash;
        static float durvalue;

        static void Preload(SDL_Renderer *render);

        static void Renderize(
            float dt, 
            SDL_Event event,
            SDL_Window* window,
            SDL_Renderer* render,
            float points,
            float lives,
            bool &pause,
            Player *player,
            ArcadeScene *scene
        );
        static void Clean();
};
 
