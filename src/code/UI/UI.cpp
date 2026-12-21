#include "UI.h"
#include "../../plugins/betterInput/betterInput.h"
#include "../../plugins/easing/Easing.h"
#include "../../Global.h"
#include <string>
#include "../../plugins/ninePatcher/ninePatcher.h"

std::string UI::playerStatus = "Normal";
float UI::timeleftdt = 0;
bool UI::eatedFrame = false;
float UI::opacityflash = 0;
float UI::negativeflash = 255;
float UI::durvalue = 0;

char* floatToString(float value) {
    static char buffer[32];
    snprintf(buffer, sizeof(buffer), "%.2f", value);
    return buffer;
}

char* format(float value) {
    static char buffer[32];

    long long num = roundf(value);

    long long M = (num / 100000) % 1000;
    long long k = (num / 1000) % 1000;
    long long u = num % 1000;

    snprintf(buffer, sizeof(buffer), "%03lld.%03lld.%03lld", M, k, u);
    return buffer;
}

int UI::sauce = 0;
float UI::saucePos = -10000.0f;
float UI::multPos = 15.0f;
float UI::aloyPos = -10000.0f;
float UI::durAloyCounter = 0.0f;
int UI::aloyFrame = 0;
int UI::pauseFrame = 0;

FC_Font* UI::fontState = nullptr;
FC_Font* UI::fontPoints = nullptr;
FC_Font* UI::fontMultp = nullptr;
FC_Font* UI::fontBullets = nullptr;

float UI::sauceAnimTime = 0.0f;
float UI::multpAnimTime = 0.0f;
float UI::pauseAnimTime = 0.0f;
float UI::statusAnimTime = 0.0f;
float UI::aloyAnimTime = 0.0f;

NinePatch aloyCont;

void UI::Preload(SDL_Renderer *render) {
    Clean();

    aloyCont.Init(Assets::UI::Panel, 42, 42, 42, 42);

    SDL_Color white = {255, 255, 255, 255};
    SDL_Color green = {0, 175, 0, 255};

    fontState = FC_CreateFont();
    FC_SetLoadingString(fontState, "NormalOuchFisheatedDedASKE M#3!:().Δ");
    FC_LoadFont(fontState, render, Assets::UI::Fonts::uniex_mono.c_str(), 24, white, TTF_STYLE_NORMAL);

    fontPoints = FC_CreateFont();
    FC_SetLoadingString(fontState, "1234567890.");
    FC_LoadFont(fontPoints, render, Assets::UI::Fonts::eas_analog.c_str(), 42, white, TTF_STYLE_NORMAL);

    fontMultp = FC_CreateFont();
    FC_SetLoadingString(fontMultp, "0123456789");
    FC_LoadFont(fontMultp, render, Assets::UI::Fonts::eas_analog.c_str(), 32, white, TTF_STYLE_NORMAL);

    fontBullets = FC_CreateFont();
    FC_SetLoadingString(fontBullets, "0123456789");
    FC_LoadFont(fontBullets, render, Assets::UI::Fonts::monogram_ext.c_str(), 64, green, TTF_STYLE_NORMAL);
}

SDL_Point mousepos;
float currentAloy = 0.0f;

void UI::Renderize(
    float dt,
    SDL_Event event,
    SDL_Window *window,
    SDL_Renderer *render,
    float points,
    float lives,
    bool &pause,
    Player *player,
    ArcadeScene *scene
    ) {

    if (!player || !render || !window) return;

    EasingFunc<Ease::QuadInOut> esc;
    esc.duration(0.5f);
    esc.scale(1.0f);

    EasingFunc<Ease::BounceOut> emtp;
    emtp.duration(0.5f);
    emtp.scale(1.0f);

    EasingFunc<Ease::Linear> eps;
    eps.duration(0.3f);
    eps.scale(1.0f);

    EasingFunc<Ease::Linear> ealy;
    ealy.duration(0.5f);
    ealy.scale(1.0f);

    SDL_Color green = {0, 175, 0, 255};

    int livesframe = (lives * 8) / 100;

    if (livesframe > 8) {
        livesframe = 8;
    }

    int windoww, windowh;
    SDL_GetRendererOutputSize(render, &windoww, &windowh);

    if (player->multiplier <= 1) {
        multpAnimTime -= dt;
        if (multpAnimTime < 0.0f) multpAnimTime = 0.0f;
    } else {
        multpAnimTime += dt;
        if (multpAnimTime > 0.5) multpAnimTime = 0.5f;
    }


    float progressmtp = emtp.get(multpAnimTime);

    float hiddenmtpY = 15.0f;
    float shownmtpY  = 110.0f;

    multPos = hiddenmtpY + (shownmtpY - hiddenmtpY) * progressmtp;

    // MULTP PANEL
    SDL_Rect srcm = { 0, 0, 140, 107 };
    SDL_FRect destm = { (float)(windoww - 170), multPos, 140, 107 };
    SDL_RenderCopyF(render, Assets::UI::Game::PanelMultip, &srcm, &destm);

    if (fontMultp) {
        Uint8 alphaMult = (player->multiplierdur <= 3.0f && player->multiplierdur > 0.0f)
        ? static_cast<Uint8>(((sinf(player->multiplierdur * 15.0f) + 1.0f) * 0.5f) * 255.0f)
        : 255;

        SDL_Color multColor = {255, 255, 255, alphaMult};
        FC_DrawColor(fontMultp, render, static_cast<float>(windoww - 125), multPos + 35.0f, multColor, "%.0f", std::floor(player->multiplier));
    }

    // Aloy Counter

    if (Global::data.aloy > currentAloy) {
        durAloyCounter = 3.0f;
        currentAloy = Global::data.aloy;
    }

    if (durAloyCounter > 0.0f) durAloyCounter -= dt;

    if (durAloyCounter > 0.0f) {
        aloyAnimTime += dt;
        if (aloyAnimTime > 0.5f) aloyAnimTime = 0.5f;
    } else {
        aloyAnimTime -= dt;
        if (aloyAnimTime < 0.0f) aloyAnimTime = 0.0f;
    }

    float progressaly = ealy.get(aloyAnimTime);

    aloyPos = -300 + (20 - -300) * progressaly; 

    aloyCont.Draw(render, aloyPos - 230, 225, 350, 92);

    SDL_Color aloycolor = {255, 255, 255, 255};
    FC_DrawColor(fontMultp, render, aloyPos + 25, 240, aloycolor, std::string("X " + std::to_string(Global::data.aloy)).c_str());

    // Sauce Roulete

    if (player->sauces.tomato && player->sauces.mayo && player->sauces.guacamole && player->sauces.kerozink) {
        sauce = 4;
    } else if (player->sauces.tomato && player->sauces.mayo && player->sauces.guacamole) {
        sauce = 3;
    } else if (player->sauces.tomato && player->sauces.mayo) {
        sauce = 2;
    } else if (player->sauces.tomato) {
        sauce = 1;
    } else {
        sauce = 0;
    }

    if (sauce == 0 && !player->AskeMode) {
        sauceAnimTime -= dt;
        if (sauceAnimTime < 0.0f) sauceAnimTime = 0.0f;
    } else {
        sauceAnimTime += dt;
        if (sauceAnimTime > 0.5f) sauceAnimTime = 0.5f;
    }

    float progresssc = esc.get(sauceAnimTime);

    float hiddenscY = (float)windowh + 50.0f;
    float shownscY  = (float)(windowh - 232);

    saucePos = hiddenscY + (shownscY - hiddenscY) * progresssc;


    int animsauce = (int)(timeleftdt * 12) % (player->AskeMode ? 10 : 5);
        

    SDL_FRect destsc =  {
        (float)(windoww - 264), saucePos,
        110 * 2, 113 * 2
    };

    SDL_GetMouseState(&mousepos.x, &mousepos.y);
    SDL_FPoint mouseposF = {(float)mousepos.x, (float)mousepos.y};

    if (SDL_PointInFRect(&mouseposF, &destsc)) {
        if (BetterInput::Mouse::onJustPressed(event, SDL_BUTTON_LEFT) && sauce >= 4) {
            player->AskeMode = true;
            player->askedur = 54.0f;

            Player::ArmorHand::currentBullets = Global::ArmorData::bullets;

            opacityflash = 255.0f;
            negativeflash = 0.0f;

            player->sauces.tomato = false;
            player->sauces.mayo = false;
            player->sauces.guacamole = false;
            player->sauces.kerozink = false;
        }
    }

    if (sauce < 4) {

        if (!player->AskeMode) {
            SDL_Rect srcsc = {
                110 * sauce, 0,
                110, 113
            };

            SDL_RenderCopyF(render, Assets::PlayerAnim::ASKE::sauceCounter, &srcsc, &destsc);
        } else {
            SDL_Rect srcsc = {
                110 * animsauce, 0,
                110, 113
            };

            SDL_RenderCopyF(render, Assets::PlayerAnim::ASKE::bulletCounter, &srcsc, &destsc);
            FC_DrawColor(fontBullets, render, (float)(windoww - 200), saucePos + 128, green, std::to_string(player->armors.currentBullets).c_str());
        }
    } else {


        SDL_Rect srcsc = {
            110 * animsauce, 0,
            110, 113
        };

        SDL_RenderCopyF(render, Assets::PlayerAnim::ASKE::sauceCounterActive, &srcsc, &destsc);
    }

    // Pause Anim and Background

    if (pause) {
        pauseAnimTime += dt;
        if (pauseAnimTime > 0.3f) pauseAnimTime = 0.3f;
    } else {
        pauseAnimTime -= dt;
        if (pauseAnimTime < 0.0f) pauseAnimTime = 0.0f;
    }

    float progressps = eps.get(pauseAnimTime);

    float opacitypause = 0 + (147.5 - 0) * progressps;

    SDL_SetRenderDrawColor(render, 0, 0, 0, (Uint8)opacitypause);
    SDL_Rect Rectpsr = {0, 0, windoww, windowh};
    SDL_RenderFillRect(render, &Rectpsr);

    // POINTS PANEL
    SDL_Rect srcp = { 0, 0, 320, 128 };
    SDL_Rect destp = { windoww - 320, 15, 320, 128 };
    SDL_RenderCopy(render, Assets::UI::Game::PanelPoints, &srcp, &destp);

    if (fontPoints) {
        FC_Draw(fontPoints, render, static_cast<float>(windoww - 280), 25.0f, "%s", format(std::floor(points)));
    }



    timeleftdt += dt;

    if (player->fisheated) {
        int currentFrameFish = (int)(timeleftdt * 12) % 4;

        SDL_Rect srcfish = { 160 * currentFrameFish, 0, 160, 140 };
        float positiony = ((float)windowh / 4) + cos((timeleftdt * 20) * 0.5);
        SDL_FRect destfish = { 15, positiony, 320, 280 };
        float rotate = sin((timeleftdt * 20) * 0.5);
        SDL_FPoint fishpoint = {160, 140};

        SDL_RenderCopyExF(
            render,
            Assets::Enemies::Fishoder::Normal,
            &srcfish,
            &destfish,
            rotate,
            &fishpoint,
            SDL_FLIP_HORIZONTAL
            );

        if (currentFrameFish == 3 && !eatedFrame) {
            player->lives -= 1;
            eatedFrame = true;
        } else if (currentFrameFish != 3) {
            eatedFrame = false;
        }
    }

    if (opacityflash > 0.0f) {
        opacityflash -= 260.0f * dt;
        if (opacityflash < 0.0f) opacityflash = 0.0f;
    }

    if (negativeflash < 255.0f) {
        negativeflash += 260.0f * dt;
        if (negativeflash > 255.0f) negativeflash = 255.0f;
    }

    statusAnimTime += dt;

    float posyst = cos(statusAnimTime * (player->CooldownDamage > 0 ? 24.0f : 6.0f)) * 2.5f;
    float posxst = sin(statusAnimTime * (player->CooldownDamage > 0 ? 24.0f : 0.0f)) * 2.5f;

    SDL_Rect spsrc = {0, 0, 360, 164};
    SDL_FRect spdest = {posxst + 15, posyst + 15, 360, 164};
    SDL_RenderCopyF(render, Assets::UI::Game::Status::StatusPanel, &spsrc, &spdest);

    if (fontState) {
        FC_Draw(fontState, render, posxst + 27.0f, posyst + 27.0f, "%s", playerStatus.c_str());
    }

    SDL_Rect lrsrc = {livesframe * 128, 0, 128, 144};
    SDL_FRect lrdest = {posxst + 164, posyst + 49, 128, 144};
    SDL_RenderCopyF(render, Assets::UI::Game::Status::LiveRoulete, &lrsrc, &lrdest);

    if (player->currentAction == CurrentAction::Fisheated) {
        durvalue = (player->fishdur * 8) / 7;
        playerStatus = "Fisheated!!";
    } else {
        if (!player->Dead) {
            if (player->CooldownDamage >= 0 && player->wasAttacked) {
                durvalue = (player->CooldownDamage * 8) / 1.5;
                playerStatus = "Ouch!!";
            } else {
                durvalue = 0;
                if (player->AskeMode) {
                    durvalue = (player->askedur * 8) / 54;
                    playerStatus = "A.S.K.E. M#Δ3!!";
                } else {
                    playerStatus = "Normal";
                }
            }
        } else {
            durvalue = 0;
            playerStatus = "Ded :(";
        }
    }

    SDL_Rect drsrc = {(int)durvalue * 128, 0, 128, 144};
    SDL_FRect drdest = {posxst + 20, posyst + 49, 128, 144};
    SDL_RenderCopyF(render, Assets::UI::Game::Status::DurRoulete, &drsrc, &drdest);

    SDL_Rect ersrc = {0, 0, 54, 60};
    SDL_FRect erdest = {posxst + 95, posyst + 138, 54, 60};
    SDL_RenderCopyF(render, Assets::UI::Game::Status::EnergyRoulete, &ersrc, &erdest);


    // Pause

    pauseFrame = (int)(0 + (4 - 0) * progressps) % 7;

    SDL_Rect srcps = {
        167 * pauseFrame, 0,
        167, 167
    };

    SDL_Rect destps = {
        32, windowh - 184,
        167, 167
    };



    SDL_RenderCopy(render, Assets::UI::Game::Pause, &srcps, &destps);

    float resetPos = 0 + (343 - 0) * progressps;

    SDL_Rect destrst = {
        (int)(windoww - resetPos), (int)(windowh - 343),
        560, 167
    };

    SDL_Rect desthm = {
        (int)(windoww - resetPos), (int)(windowh - 510),
        560, 167
    };

    SDL_RenderCopy(render, Assets::UI::Game::Home, NULL, &desthm);

    SDL_RenderCopy(render, Assets::UI::Game::Restart, NULL, &destrst);

    SDL_Point mousep;

    if (BetterInput::Mouse::onJustPressedwithPosition(event, SDL_BUTTON_LEFT, mousep)) {
        if (SDL_PointInRect(&mousep, &destps)) {
            pause = !pause;
        }
        if (SDL_PointInRect(&mousep, &desthm)) {
            Global::CurrentScene = SCENES::MENU;
            opacityflash = 255.0f;
            pause = false;
        }
        if (SDL_PointInRect(&mousep, &destrst)) {
            scene->generate();
            pause = false;
        }
    }

    SDL_SetRenderDrawBlendMode(render, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(render, 255, 255, 255, (Uint8)opacityflash);
    SDL_Rect Rect = {0, 0, windoww, windowh};
    SDL_RenderFillRect(render, &Rect);
}

void UI::Clean() {
    if (fontState)  { FC_FreeFont(fontState);  fontState = nullptr; }
    if (fontPoints) { FC_FreeFont(fontPoints); fontPoints = nullptr; }
    if (fontMultp)  { FC_FreeFont(fontMultp);  fontMultp = nullptr; }
    if (fontBullets)  { FC_FreeFont(fontBullets);  fontBullets = nullptr; }
}
