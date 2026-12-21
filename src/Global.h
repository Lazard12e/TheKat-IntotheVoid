#pragma once
#include "include/SDL2/SDL.h"
#include <string>
#include <random>

enum class SCENES {ARCADE, MENU};

struct Data {
    int aloy;
    float Score;
    int CurrentArmor = 5;
};

class Global {
    public:
         
        static Data data;
        static SCENES CurrentScene;
        
        static std::mt19937 randomWorld;

        static bool gamepad;

        static SDL_Point renderSize;

        static bool AskeMode;
        static int Aloy;

        struct ArmorData {
            inline static std::string name = "";
            inline static float size = 0;
            inline static float cooldown = 0;
            inline static int bullets = 0;
            inline static bool canPressed;
            inline static SDL_Texture* ammo = nullptr;
            struct Particles {
                inline static bool active = false;
                inline static bool fire = false;
                inline static SDL_Texture* assets = nullptr;
                inline static int count = 0;
            };
        };
};
