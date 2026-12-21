#pragma once
#include "../../include/SDL2/SDL_render.h"
#include "../../include/SDL2/SDL_ttf.h"
#include <string>
#include "../../include/SDL2/SDL_mixer.h"



namespace Assets {

    inline std::string CurrentKat;
    inline SDL_Texture* Logo;
    inline std::string prefix;

    namespace Musics {
        inline Mix_Music* IntotheVoid;
        inline Mix_Music* Menu;
        inline Mix_Music* Burnyan;
    }

    namespace Sounds {
        inline Mix_Chunk* Damage;
        inline Mix_Chunk* DamageEnemie;
        inline Mix_Chunk* Explotion;
        inline Mix_Chunk* Katched;
        inline Mix_Chunk* Aloyched;
    }

    namespace PlayerAnim {
        inline SDL_Texture* idle;
        inline SDL_Texture* walk;
        inline SDL_Texture* jump;
        inline SDL_Texture* fall;
        inline SDL_Texture* swim;
        inline SDL_Texture* damage;

        namespace ASKE {
            inline SDL_Texture* idle;
            inline SDL_Texture* walk;
            inline SDL_Texture* jump;
            inline SDL_Texture* fall;
            inline SDL_Texture* swim;

            inline SDL_Texture* gun;
            inline SDL_Texture* sight;
            inline SDL_Texture* sauceCounter;
            inline SDL_Texture* sauceCounterActive;
            inline SDL_Texture* bulletCounter;

            inline Mix_Chunk* sound;
        }
    };

    inline SDL_Texture* Background;
    inline SDL_Texture* BackgroundM;
    inline SDL_Texture* Platforms[8];
    inline SDL_Surface* icon;

    namespace Collectoon {
        inline SDL_Texture* Food[13];

        inline SDL_Texture* Aloy;

        inline SDL_Texture* Disk;
    };

    namespace FX {
        inline SDL_Texture* Explotion;
    }

    namespace Enemies {
        namespace Fishoder {
            inline SDL_Texture* Normal;
            inline SDL_Texture* Ouch;
        }
        namespace Shadowner {
            inline SDL_Texture* Normal;
            inline SDL_Texture* Ouch;
        }
        namespace Spikader {
            inline SDL_Texture* Normal;
        }
    }

    namespace Water {
        inline SDL_Texture* Normal;
    }

    namespace UI {

        inline SDL_Texture* Panel;
        inline SDL_Texture* PanelNoScreen;

        namespace Game {
            inline SDL_Texture* PanelPoints;
            inline SDL_Texture* PanelMultip;

            inline SDL_Texture* Pause;

            inline SDL_Texture* Restart;
            inline SDL_Texture* Home;

            namespace Status {
                inline SDL_Texture* StatusPanel;
                inline SDL_Texture* LiveRoulete;
                inline SDL_Texture* DurRoulete;
                inline SDL_Texture* EnergyRoulete;
            }
        }

        namespace Menu {
            inline SDL_Texture* Play;
            inline SDL_Texture* Shop;
            inline SDL_Texture* Quest;
            inline SDL_Texture* Adv;

            inline SDL_Texture* Players;
            inline SDL_Texture* Conf;

            inline SDL_Texture* Quit;
        }

        namespace Fonts {
            inline std::string eas_analog;
            inline std::string uniex_mono;
            inline std::string monogram_ext;
        };
    };

    void LoadAll(SDL_Renderer* render);
    void LoadCurrent(SDL_Renderer* render, std::string JSONpath);
    //void SetCurrentKat(const std::string& jsonPath);
}
