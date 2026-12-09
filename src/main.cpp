#include "include/SDL2/SDL_events.h"
#include "include/SDL2/SDL_gamecontroller.h"
#include "include/SDL2/SDL_mixer.h"
#include "include/SDL2/SDL_mouse.h"
#include "include/SDL2/SDL_rect.h"
#include "include/SDL2/SDL_render.h"
#include "include/SDL2/SDL_stdinc.h"
#include "include/SDL2/SDL_timer.h"
#include "include/SDL2/SDL_ttf.h"
#include "include/SDL2/SDL_video.h"
#include "include/SDL2/SDL.h"

#include <cstdlib>
#include "time.h"

#include "scenes/arcade/arcade.h"

#include "assets/download/assets.h"
#include "plugins/camera/camera.h"
#include "plugins/betterInit/betterInit.hpp"
#include "plugins/betterInput/betterInput.h"
#include "Global.h"
#include "code/UI/UI.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

SCENES Global::CurrentScene = SCENES::MENU;
SDL_Point Global::renderSize = {0, 0};
bool Global::gamepad = false;

struct Gamectx {
    double &dt;
    Uint32 &last_time;
    bool &moving;
    SDL_Event &event;
    bool &loop;
    SDL_Renderer* &render;
    SDL_Window* &window;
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

void mainLoop(
    void* arg
) {

    Gamectx *ctx = static_cast<Gamectx*>(arg);
    while (SDL_PollEvent(&ctx->event)) {
            if (ctx->event.type == SDL_QUIT) {
                ctx->loop = false;
            }
        }

        int w, h;

        BetterInput::update();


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
                ctx->arcadescn.generate();
            } else { 
                ctx->CamSpeed = 120;
                ctx->playPos = {0, (float)-h * 2};
            }
            ctx->LastScene = Global::CurrentScene;
        }

        

        Uint32 current_time = SDL_GetTicks();
        ctx->dt = (current_time - ctx->last_time) / 1000.0; 
        ctx->last_time = current_time;

        //xtest += 20 * dt;

        
        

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
            SDL_Rect playsrc = {0, 0, 440, 74};
            SDL_FRect playdest = {-200 * 1.5, (float)h / 2, 440 * 1.5, 74 * 1.5};

            SDL_Point mousepos;


            if (BetterInput::Mouse::onJustPressedwithPosition(ctx->event, SDL_BUTTON_LEFT, mousepos)) {
                SDL_FPoint mousefpos = {(float)mousepos.x, (float)mousepos.y}; 
                if (SDL_PointInFRect(&mousefpos, &playdest)) {
                    Global::CurrentScene = SCENES::ARCADE;
                }
            }

            SDL_RenderCopyF(ctx->render, Assets::UI::Menu::Play, &playsrc, &playdest);

            SDL_Rect logosrc = {0, 0, 190, 143};
            SDL_FRect logodest = {(w / 2.0f) - 190.0f + 140.0f, (h / 2.0f) - 143.0f - 40.0f, 190.0f * 2, 143.0f * 2};
            SDL_RenderCopyF(
                ctx->render, 
                Assets::Logo, 
                &logosrc, 
                &logodest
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


    int result = BetterInit::loadSDLwithGamepad(
        { "The Kat - Clangs Into the Void!", winW, winH, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE, Assets::icon },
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


    if (TTF_Init() == -1) {
        SDL_Log("Oh, the Font! Uhhh %s", TTF_GetError());
    }

    Mix_Init(MIX_INIT_OGG);

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        SDL_Log("Oh, the Audio! Uhhh %s", Mix_GetError());
    }


    Assets::LoadAll(render);
    Assets::LoadCurrent(render, "assets/json/players/thekat.json");
    srand(time(NULL));

    
    Mix_PlayMusic(Assets::Musics::IntotheVoid, -1);
    
    UI::Preload(render);

    bool loopithing = true;
    SDL_Event event;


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

    Gamectx ctx = {dt, last_time, moving, event, loopithing, render, window, LastScene, cam, arcadescn, playPos, CamSpeed, desplb1X, desplb2X};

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

    BetterInit::unloadSDLwithGamepad(render, window, pad);

    SDL_Quit();

    return 0;
}
