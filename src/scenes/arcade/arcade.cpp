#include "arcade.h"
#include "../../plugins/betterInput/betterInput.h"
#include "../../code/UI/UI.h"
#include <vector>
#include "../../Global.h"
#include "../../plugins/camera/camera.h"
#include <math.h>

std::vector<Platform> ArcadeScene::platforms_map(50);
std::vector<Collectoon> ArcadeScene::collectoon_map(70);

std::vector<Fishoder> ArcadeScene::fishoder_entitys(14);
std::vector<Shadowner> ArcadeScene::shadowner_entitys(14);
std::vector<Spikader> ArcadeScene::spikader_entitys(14);

std::vector<Water> ArcadeScene::water_map(8);

bool ArcadeScene::pause = false;

float cooldown = 0;

bool ArcadeScene::isMoving(bool Stop, bool onFloor, PlatformType CurrentPlat) {
    

    if (onFloor) {
        
        if (CurrentPlat == PlatformType::TranspLeft) {
            return true;
        }
        
        else if (CurrentPlat == PlatformType::TranspRight) {
            return true;
        } else if (CurrentPlat != PlatformType::TranspRight && CurrentPlat != PlatformType::TranspLeft) {
            if (!Stop) {
                return true;
            }
        }

    } else {
        if (CurrentPlat != PlatformType::TranspRight && CurrentPlat != PlatformType::TranspRight) {
            if (!Stop) {
                return true;
            }
        } else if (CurrentPlat == PlatformType::TranspRight || CurrentPlat == PlatformType::TranspLeft) {
            if (!Stop) {
                return true;
            }
        }
    }

    return false;
}


void ArcadeScene::generate() {

    auto rng = [](int min, int max) {
        return std::uniform_int_distribution<int>(min, max)(Global::randomWorld);
    };


    player.position = {0.0f, 0.0f};
    player.Vel_Y = 0.0f;
    player.lives = 100.0f;
    player.points = 0.0f;
    player.multiplier = 1.0f;
    player.Apply_World_Speed = 150.0f;
    player.Current_World_Speed = 150.0f;
    player.stop = false;
    player.canStop = false;
    player.isOnFloor = false;
    player.fisheated = false;
    player.CooldownDamage = 0.0f;
    player.wasAttacked = false;
    player.Dead = false;
    player.currentAction = CurrentAction::Normal;

    UI::timeleftdt = 0;
    UI::opacityflash = 255;
    UI::negativeflash = 0;
    UI::eatedFrame = false;

    player.Create();

    for (int i = 0; i < platforms_map.size(); i++) {
        int anim = 0;
        int ix3 = i + 3;

        if (rng(0, 99) < 30) {
            anim = rng(0, 7);
        } else {
            anim = 0;
        }

        int RowRandi = rng(-5, 5);
        int RowSepare = RowRandi * 2;

        platforms_map[i].Create(
            {
                (float)i * 64,
                (float)RowSepare * 64
            }, 
                (PlatformType)anim, 
            rng(3, 7)
        );
    }

    for (int i = 0; i < collectoon_map.size(); i++) {
        int anim = 0;
        anim = rng(0, 12);

        collectoon_map[i].Create(
            {
                (float)i * 64,
                (float)(rng(-16, 16)) * 64
            }, 
                (FoodType)anim,
                1 + i
        );
    }

    for (int i = 0; i < fishoder_entitys.size(); i++) {

        bool activated = (rng(0, 99) < 30);

        fishoder_entitys[i].Create(
            {
                (float)i * 320,
                (float)(rng(-16, 16)) * 280
            }, 
            activated
        );
    };

    for (int i = 0; i < shadowner_entitys.size(); i++) {
        bool activated = (rng(0, 99) < 30);

        shadowner_entitys[i].Create(
            {
                (float)i * 184,
                (float)(rng(-16, 16)) * 128
            }, 
            activated
        );
    }

    for (int i = 0; i < spikader_entitys.size(); i++) {
        bool activated = (rng(0, 99) < 30);

        spikader_entitys[i].Create(
            {
                (float)i * 104,
                (float)(rng(-16, 16)) * 104
            }, 
            activated
        );
    }

    for (int i = 0; i < water_map.size(); i++) {
        water_map[i].Create(
            {
                (float)i * 228,
                (float)(rng(-16, 16)) * 128
            }
        );
    }
}

bool wasAskeMode = false;

void ArcadeScene::Update(float dt, SDL_Event event, SDL_Window *window, SDL_Renderer *render, SDL_FPoint &playerpos, float &WorldSpeed, SDL_FPoint cam, bool &moving) {
    if (BetterInput::Keyboard::onJustPressed(event, SDL_SCANCODE_R)) {
        generate();
    }

    bool fisheated = player.fisheated;
    bool movingp = isMoving(player.stop, player.isOnFloor, player.WhatPlatformIs);

    moving = movingp;
        
    playerpos = player.position;
    WorldSpeed = player.Current_World_Speed;

    if (player.position.y > 2500) {
        generate();
    }

    if (player.AskeMode != wasAskeMode) {
        if (player.AskeMode) {
            Mix_PlayMusic(Assets::Musics::Burnyan, -1);
        } else {
            Mix_PlayMusic(Assets::Musics::IntotheVoid, -1);
        }
        wasAskeMode = player.AskeMode;
    }

    if (!pause) {

        player.Update(dt, window, event, movingp, cam);

        if (!fisheated && !player.Dead) {
            player.CheckCollide(dt, platforms_map, collectoon_map, water_map);
            player.CheckCollideEntitys(dt, fishoder_entitys, shadowner_entitys, spikader_entitys);
        }

        for (Platform &platforms : platforms_map) platforms.Update(dt, player.Current_World_Speed, movingp, platforms_map);
        for (Collectoon &collectoons : collectoon_map) collectoons.Update(dt, player.Current_World_Speed, movingp);
        for (Shadowner &shad : shadowner_entitys) shad.Update(dt, player.position, player.Current_World_Speed, movingp, (!fisheated && player.CooldownDamage <= 0));
        for (Fishoder &fish : fishoder_entitys) fish.Update(dt, player.Current_World_Speed, movingp);
        for (Spikader &spiky : spikader_entitys) spiky.Update(dt, player.Current_World_Speed, movingp);
        for (Water &wat : water_map) wat.Update(dt, player.Current_World_Speed, movingp);



        if (player.AskeMode) {
            if (cooldown <= 0) {


                if (!Global::ArmorData::Particles::fire && !Global::ArmorData::canPressed) {
                    if (BetterInput::Mouse::onJustPressed(event, SDL_BUTTON_LEFT)) {
                        player.armors.Shoot(fishoder_entitys, shadowner_entitys, spikader_entitys, platforms_map, window);
                        cooldown = Global::ArmorData::cooldown;
                    }
                } else {
                    if (BetterInput::Mouse::onPressed(SDL_BUTTON_LEFT)) {
                        player.armors.Shoot(fishoder_entitys, shadowner_entitys, spikader_entitys, platforms_map, window);
                        cooldown = Global::ArmorData::cooldown;
                    }
                }
            } else {
                if (!Global::ArmorData::Particles::fire) {
                    float dur = 0.5;
                    Camera::shake(dt, 40, 4, dur);
                }
                cooldown -= dt;
            }
        }
    }
}

void ArcadeScene::Render(float dt, SDL_Event event, SDL_Window* window, SDL_Renderer *render, SDL_FPoint cam) {

    bool fisheated = player.fisheated;

    for (Platform &platforms : platforms_map) platforms.Draw(render, cam);
    for (Collectoon &collectoons : collectoon_map) collectoons.Draw(render, cam);
    for (Shadowner &shad : shadowner_entitys) shad.Draw(render, cam);
    for (Spikader &spiky : spikader_entitys) spiky.Draw(render, cam);
    for (Fishoder &fish : fishoder_entitys) fish.Draw(render, cam);
    for (Water &wat : water_map) wat.Draw(render, cam);
        

    UI::Renderize(dt, event, window, render, player.points, player.lives, pause, &player, this);

    if (!fisheated) {
        player.func.Draw(render, cam);
    }
}
