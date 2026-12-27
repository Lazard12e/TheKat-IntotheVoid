#include "include/SDL2/SDL_FontCache.h"
#include "include/SDL2/SDL_events.h"
#include "include/SDL2/SDL_gamecontroller.h"
#include "include/SDL2/SDL_log.h"
#include "include/SDL2/SDL_mixer.h"
#include "include/SDL2/SDL_mouse.h"
#include "include/SDL2/SDL_pixels.h"
#include "include/SDL2/SDL_rect.h"
#include "include/SDL2/SDL_render.h"
#include "include/SDL2/SDL_stdinc.h"
#include "include/SDL2/SDL_timer.h"
#include "include/SDL2/SDL_ttf.h"
#include "include/SDL2/SDL_video.h"
#include "include/SDL2/SDL.h"

#include "plugins/easing/Easing.h"

#include <cstddef>
#include <cstdlib>
#include <random>
#include <string>
#include <functional>
#include "plugins/easing/Easing/Types.h"
#include "time.h"

#include "scenes/arcade/arcade.h"

#include "assets/download/assets.h"
#include "plugins/camera/camera.h"
#include "plugins/betterInit/betterInit.hpp"
#include "plugins/betterInput/betterInput.h"
#include "plugins/saveData/saveData.h"
#include "plugins/ninePatcher/ninePatcher.h"
#include "plugins/textingBox/textingBox.h"
#include "Global.h"
#include "code/UI/UI.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

char* formatscr(float value) {
    static char buffer[32];

    long long num = roundf(value);

    long long M = (num / 100000) % 1000;
    long long k = (num / 1000) % 1000;
    long long u = num % 1000;

    snprintf(buffer, sizeof(buffer), "%03lld.%03lld.%03lld", M, k, u);
    return buffer;
}

SCENES Global::CurrentScene = SCENES::MENU;
std::mt19937 Global::randomWorld;
SDL_Point Global::renderSize = {0, 0};
bool Global::gamepad = false;
bool play = false;
bool Global::AskeMode = false;
Data Global::data = {0, 0, 0};

float timeleftdt = 0;

FC_Font* score;
NinePatch panel;
NinePatch paneltop;
TextBox seed = {{20.0f, 0.0f, 256.0f, 108.0f}, "", "Seed"};

struct Gamectx {
    double &dt;
    Uint32 &last_time;
    bool &moving;
    SDL_Event &event;
    bool &loop;
    SDL_Renderer* &render;
    SDL_Window* &window;
    SDL_GameController* &pad;
    SCENES &LastScene;
    Camera &cam;
    ArcadeScene &arcadescn;
    SDL_FPoint &playPos;
    float &CamSpeed;
    float &desplb1X;
    float &desplb2X;
};

void Camera::shake(float dt, float freq, float amp, float& dur) {
    position.x -= lastOffset.x;
    position.y -= lastOffset.y;

    if (dur > 0.0f) {
        elapsedTime += dt;
        dur -= dt;

        lastOffset.x = cosf(elapsedTime * freq) * amp;
        lastOffset.y = sinf(elapsedTime * freq * 1.1f) * amp;

        position.x += lastOffset.x;
        position.y += lastOffset.y;
    } else {
        elapsedTime = 0.0f;
        lastOffset = {0.0f, 0.0f};
    }
}

void RenderParallaxLayer(
    SDL_Renderer* render,
    SDL_Texture* texture,
    float& scrollX,
    float camY,
    float speedX,
    float parallaxFactor,
    float dt,
    int screenW,
    int screenH
) {
    int texW = 0, texH = 0;
    SDL_QueryTexture(texture, nullptr, nullptr, &texW, &texH);
    if (texW <= 0 || texH <= 0) return;

    float tileW = texW * 2.0f;
    float tileH = texH * 2.0f;

    scrollX = fmodf(scrollX + speedX * dt, tileW);
    if (scrollX < 0.0f) scrollX += tileW;

    float scrollY = fmodf(camY / parallaxFactor, tileH);
    if (scrollY < 0.0f) scrollY += tileH;

    for (float y = -scrollY; y < screenH; y += tileH) {
        for (float x = -scrollX; x < screenW; x += tileW) {
            SDL_FRect dest = { x, y, tileW, tileH };
            SDL_RenderCopyF(render, texture, nullptr, &dest);
        }
    }
}

float playAnimTime = 0.0f;
float offsetYPlay = 0.0f;
float offsetXPlay = 0.0f;
float offsetXApart = 0.0f;
float offsetXScore = 0.0f;
float offsetXQuest = 0.0f;
float offsetXShop = 0.0f;
float offsetXExit = 0.0f;

EasingFunc<Ease::BackInOut> ep;

void mainLoop(
    void* arg
) {

    ep.scale(1.0f);
    ep.duration(0.5f);

    Gamectx *ctx = static_cast<Gamectx*>(arg);
    BetterInput::update();
    while (SDL_PollEvent(&ctx->event)) {
            BetterInput::Touch::handleEvent(ctx->event, Global::renderSize.x, Global::renderSize.y);

            if (ctx->event.type == SDL_QUIT) {
                ctx->loop = false;
            }
            if (Global::CurrentScene == SCENES::MENU) {
                seed.handleEvent(ctx->event);
            }            
        }

        int w, h;
       
        
        SDL_GetRendererOutputSize(ctx->render, &w, &h);
        if (Global::renderSize.x != w) {
            Global::renderSize.x = w;
        }

        if (Global::renderSize.y != h) {
            Global::renderSize.y = h;
        }

        if (BetterInput::Keyboard::onJustPressed(ctx->event, SDL_SCANCODE_KP_ENTER) || BetterInput::Gamepad::onJustPressed(ctx->event, 0, SDL_CONTROLLER_BUTTON_START)) {
            Global::CurrentScene = SCENES::ARCADE;
        } else if (BetterInput::Keyboard::onJustPressed(ctx->event, SDL_SCANCODE_ESCAPE) || BetterInput::Gamepad::onJustPressed(ctx->event, 0, SDL_CONTROLLER_BUTTON_BACK)) {
            Global::CurrentScene = SCENES::MENU;
        }

        if (ctx->LastScene != Global::CurrentScene) {
            if (Global::CurrentScene == SCENES::ARCADE) {
                Mix_PlayMusic(Assets::Musics::IntotheVoid, -1);
                ctx->arcadescn.generate();
                play = false;
            } else { 
                Mix_PlayMusic(Assets::Musics::Menu, -1);
                ctx->CamSpeed = 120;
                Save::saveData(Global::data);
                ctx->playPos = {0, (float)-h * 2};
            }
            ctx->LastScene = Global::CurrentScene;
        }


        Uint32 current_time = SDL_GetTicks();
        ctx->dt = (current_time - ctx->last_time) / 1000.0; 
        ctx->last_time = current_time;

        //xtest += 20 * dt;
        
        timeleftdt += ctx->dt;

        if (play) {
            playAnimTime += ctx->dt;
            if (playAnimTime > 0.5f) playAnimTime = 0.5f;
        } else {
            playAnimTime -= ctx->dt;
            if (playAnimTime < 0.0f) playAnimTime = 0.0f;
        }

        float progressplay = ep.get(playAnimTime);

        SDL_SetRenderDrawColor(ctx->render, 0, 0, 0, 255);   
        SDL_RenderClear(ctx->render);

        if (Global::CurrentScene == SCENES::ARCADE) {
            ctx->arcadescn.Update(ctx->dt, ctx->event, ctx->window, ctx->render, ctx->playPos, ctx->CamSpeed, ctx->cam.position, ctx->moving);
        }

        ctx->cam.position.x += ((ctx->playPos.x - 100.0f) - ctx->cam.position.x) * (ctx->dt * 5);
        ctx->cam.position.y += ((ctx->playPos.y - 250.0f) - ctx->cam.position.y) * (ctx->dt * 5);

        float speedLayer1 = ctx->moving ? ((ctx->CamSpeed / 5.0f) + 80.0f) : 80.0f;
        float speedLayer2 = ctx->moving ? ((ctx->CamSpeed / 4.0f) + 80.0f) : 160.0f;

        RenderParallaxLayer(ctx->render, Assets::Background,  ctx->desplb1X, ctx->cam.position.y, speedLayer1, 5.0f, ctx->dt, w, h);
        RenderParallaxLayer(ctx->render, Assets::BackgroundM, ctx->desplb2X, ctx->cam.position.y, speedLayer2, 4.0f, ctx->dt, w, h);

        if (Global::CurrentScene == SCENES::ARCADE) {
            ctx->arcadescn.Render(ctx->dt, ctx->event,ctx-> window, ctx->render, ctx->cam.position);

            Mix_VolumeMusic(86);
        } else if (Global::CurrentScene == SCENES::MENU) {
            Mix_VolumeMusic(MIX_MAX_VOLUME);

            

            offsetYPlay = 0 + (150 - 0) * progressplay;
            offsetXScore = -600 + (20 - -600) *progressplay;
            offsetXApart = 0 + (-400 - 0) * progressplay;

            paneltop.Draw(ctx->render, 0, -48, w, 32);
            panel.Draw(ctx->render, offsetXScore - 100,  ((float)h / 2) - 89, 500, 128);

            SDL_FPoint scorePos = {offsetXScore, ((float)h / 2) - 64.0f};

            FC_DrawColor(
                score, 
                ctx->render, 
                scorePos.x, 
                scorePos.y, 
                {255, 255, 255, 255}, 
                "Score: %s", 
                formatscr(Global::data.Score) 
            );

            SDL_FRect playdest = {(-200.0f * 1.5f) + offsetXPlay, (((float)h / 2) - 50.25f) - offsetYPlay, 440 * 1.5, 67 * 1.5};
            SDL_FRect shopdest = {((-200.0f * 1.5f) + offsetXApart) + offsetXShop, (((float)h / 2) - 45.0f) - 111, 440 * 1.5, 66 * 1.5};
            SDL_FRect questdest = {((-200.0f * 1.5f) + offsetXApart) + offsetXQuest, (((float)h / 2) - 45.0f) + 111, 440 * 1.5, 66 * 1.5};
            SDL_FRect charadest = {w - 202.0f, h - 202.0f, 128 * 1.3, 128 * 1.3};
            SDL_FRect confdest = {w - 404.0f, h - 202.0f, 128 * 1.3, 128 * 1.3};

            SDL_Point mousepos;

            SDL_GetMouseState(&mousepos.x, &mousepos.y);

            seed.draw(ctx->render, score);
            seed.box.y = ((float)h / 2) + 64.0f;
            seed.box.x = offsetXScore;
            
            SDL_FPoint mousefpos = {(float)mousepos.x, (float)mousepos.y}; 
            if (SDL_PointInFRect(&mousefpos, &playdest)) {
                if (BetterInput::Mouse::onJustPressed(ctx->event, SDL_BUTTON_LEFT)) {
                    unsigned int finalSeed = 0;
                    if (seed.text.empty()) {
                        finalSeed = static_cast<unsigned int>(time(NULL));
                    } else {
                        finalSeed = static_cast<unsigned int>(std::hash<std::string>{}(seed.text));
                    }
                    Global::randomWorld.seed(finalSeed);
                    
                    if (play) Global::CurrentScene = SCENES::ARCADE; 
                    else play = true;
                }
                offsetXPlay += (25.0f - offsetXPlay) * (ctx->dt * 20);
            } else offsetXPlay += (0.0f - offsetXPlay) * (ctx->dt * 20);
            
            if (SDL_PointInFRect(&mousefpos, &shopdest)) offsetXShop += (25.0f - offsetXShop) * (ctx->dt * 20);
            else offsetXShop += (0.0f - offsetXShop) * (ctx->dt * 20);

            if (SDL_PointInFRect(&mousefpos, &questdest)) offsetXQuest += (25.0f - offsetXQuest) * (ctx->dt * 20);
            else offsetXQuest += (0.0f - offsetXQuest) * (ctx->dt * 20);

            SDL_RenderCopyF(
                ctx->render, 
                Assets::UI::Menu::Play, 
                NULL, 
                &playdest
            );

            SDL_SetTextureColorMod(Assets::UI::Menu::Shop, 55, 55, 55);
            SDL_RenderCopyF(
                ctx->render, 
                Assets::UI::Menu::Shop, 
                NULL, 
                &shopdest
            );

            SDL_SetTextureColorMod(Assets::UI::Menu::Quest, 55, 55, 55);
            SDL_RenderCopyF(
                ctx->render, 
                Assets::UI::Menu::Quest, 
                NULL, 
                &questdest
            );

            SDL_SetTextureColorMod(Assets::UI::Menu::Players, 55, 55, 55);
            SDL_RenderCopyF(ctx->render, Assets::UI::Menu::Players, NULL, &charadest);

            SDL_SetTextureColorMod(Assets::UI::Menu::Conf, 55, 55, 55);
            SDL_RenderCopyF(ctx->render, Assets::UI::Menu::Conf, NULL, &confdest);
            // EXIT / BACK

            SDL_FRect exitdest = {((float)w - 227.0f) + offsetXExit, 64, 227 * 1.5, 71 * 1.5};

            if (SDL_PointInFRect(&mousefpos, &exitdest)) {
                if (BetterInput::Mouse::onJustPressed(ctx->event, SDL_BUTTON_LEFT)) {
                    if (play) play = false;
                    else ctx->loop = false;
                }
                offsetXExit += (-113.5f - offsetXExit) * (ctx->dt * 20);
            } else offsetXExit += (0.0f - offsetXExit) * (ctx->dt * 20);

            SDL_RenderCopyF(ctx->render, Assets::UI::Menu::Quit, NULL, &exitdest);

            // LOGO

            float floatlogoy = cos(timeleftdt * 3) * 10.0;
            float floatlogorotate = sin(timeleftdt * 3) * 5.0;

            SDL_Rect logosrc = {0, 0, 190, 143};
            SDL_FRect logodest = {(w / 2.0f) - 190.0f + 140.0f, ((h / 2.0f) - 143.0f) - floatlogoy, 190.0f * 2, 143.0f * 2};
            SDL_RenderCopyExF(
                ctx->render, 
                Assets::Logo, 
                &logosrc, 
                &logodest,
                floatlogorotate,
                NULL,
                SDL_FLIP_NONE
            );

        }

        SDL_RenderPresent(ctx->render);

        #ifdef __EMSCRIPTEN__
        if (!ctx->loop) {
            emscripten_cancel_main_loop();
        }
        #endif
}


int main(int argc, char **argv) {


    SDL_GameController* pad;
    SDL_Window* window;
    SDL_Renderer* render;

    ArcadeScene arcadescn;

    int winW = 1280;
    int winH = 720;

    #ifdef __vita__
        winW = 960;
        winH = 544;
    #endif
    

    Uint32 flags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE ;

    #ifdef __ANDROID__
        flags = SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN;
    #elif __EMSCRIPTEN__
        flags = SDL_WINDOW_SHOWN;
    #else
        flags = SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN;
    #endif

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

    int result = BetterInit::loadSDLwithGamepad(
        { "The Kat - Clangs Into the Void!", winW, winH, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, flags, Assets::icon },
        { -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED },
        pad, 
        window, 
        render
    );

    if (result != 0) {
        return result;
    }

    #ifdef __vita__
        SDL_RenderSetLogicalSize(render, 960, 544);
    #endif

    #ifdef __EMSCRIPTEN__ 
        SDL_RenderSetLogicalSize(render, 1280, 720);
    #endif

    if (TTF_Init() == -1) {
        SDL_Log("Oh, the Font! Uhhh %s", TTF_GetError());
    }

    Mix_Init(MIX_INIT_OGG);

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        SDL_Log("Oh, the Audio! Uhhh %s", Mix_GetError());
    }

    Global::data = Save::loadData();

    Assets::LoadAll(render);
    Assets::LoadCurrent(render, "assets/json/players/thekat.json");
    srand(time(NULL));

    SDL_Color white = {255, 255, 255, 255};

    score = FC_CreateFont();
    FC_SetLoadingString(score, "1234567890.Score: ");
    FC_LoadFont(score, render, Assets::UI::Fonts::eas_analog.c_str(), 42, white, TTF_STYLE_NORMAL);
    
    Mix_PlayMusic(Assets::Musics::Menu, -1);
    
    UI::Preload(render);

    bool loopithing = true;
    SDL_Event event;

    panel.Init(Assets::UI::Panel, 48, 48, 48, 48);
    paneltop.Init(Assets::UI::PanelNoScreen, 48, 48, 48, 48);


    bool moving = false;

    Camera cam;
    float xtest;

    cam.zoom = 1.5;

    double dt = 0.0;
    Uint32 last_time = SDL_GetTicks();
    float desplb1X = 0;
    float desplb2X = 0;

    SCENES LastScene = SCENES::ARCADE;

    SDL_FPoint playPos = {0, 0};
    float CamSpeed = 120;

    Gamectx ctx = {
        dt, 
        last_time, 
        moving, 
        event, 
        loopithing, 
        render, 
        window, 
        pad,
        LastScene, 
        cam, 
        arcadescn, 
        playPos, 
        CamSpeed, 
        desplb1X, 
        desplb2X
    };

    #ifdef __EMSCRIPTEN__ 
        emscripten_set_main_loop_arg(mainLoop, &ctx, 0, 1);
    #else
        while (loopithing) {
            mainLoop(&ctx);
        }
    #endif

    UI::Clean();

    TTF_Quit();

    Mix_CloseAudio();
    Mix_Quit();
    SDL_Log("Bye :)");

    BetterInit::unloadSDLwithGamepad(render, window, pad);

    SDL_Quit();

    return 0;
}
