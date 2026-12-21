#include "collectoon.h"
#include "../../assets/download/assets.h"
#include "../../include/SDL2/SDL_rect.h"
#include "../../include/SDL2/SDL_render.h"
#include "../../Global.h"
#include <SDL2/SDL_render.h>
#include <cmath>
#include <cstdlib>

SDL_Texture* Collectoon::LoadTexture(CollectoonType ct, FoodType ft) {

    foodType = ft;
    type = ct;

    switch (ct) {
        case CollectoonType::Ammo: return Global::ArmorData::ammo; break;
        case CollectoonType::Aloy: return Assets::Collectoon::Aloy; break;
        default: switch (ft) {
            case FoodType::Ketchup: return Assets::Collectoon::Food[0]; break;
            case FoodType::Cookie: return Assets::Collectoon::Food[1]; break;
            case FoodType::PotatoMcMaco: return Assets::Collectoon::Food[2]; break;
            case FoodType::ToddyCake: return Assets::Collectoon::Food[3]; break;
            case FoodType::Brocolee: return Assets::Collectoon::Food[4]; break;
            case FoodType::HawaianPizza: return Assets::Collectoon::Food[5]; break;
            case FoodType::Hamburgo: return Assets::Collectoon::Food[6]; break;
            case FoodType::UghFish: return Assets::Collectoon::Food[7]; break;
            case FoodType::ChocoMcMaco: return Assets::Collectoon::Food[8]; break;
            case FoodType::BismolOtpep: return Assets::Collectoon::Food[9]; break;
            case FoodType::Mayo: return Assets::Collectoon::Food[10]; break;
            case FoodType::Guacamole: return Assets::Collectoon::Food[11]; break;
            case FoodType::Kerozink: return Assets::Collectoon::Food[12]; break;
        } break;
    }
    return nullptr;
}

void Collectoon::Create(SDL_FPoint pos, FoodType ft, int cid) {
    position = pos;
    sprite = LoadTexture(CollectoonType::Food, ft);
    id = cid;
}

void Collectoon::Regenerate() {

    std::uniform_int_distribution<int> animRand(0, 13);
    std::uniform_int_distribution<int> RandY(-16, 16);
    std::uniform_int_distribution<int> randAske(0, 99);
    std::uniform_int_distribution<int> randAloy(0, 99);

    Vel_Y = -250;
    timeleftdt = 0; 
    Katched = false;
    
    position.y = (RandY(Global::randomWorld)) * 64;
    if (Global::AskeMode && randAske(Global::randomWorld) > 95) {
        sprite = LoadTexture(CollectoonType::Ammo, FoodType::Ketchup);
    } else { 
        if (randAloy(Global::randomWorld) > 90) sprite = LoadTexture(CollectoonType::Aloy, FoodType::Ketchup);
        else sprite = LoadTexture(CollectoonType::Food, (FoodType)(animRand(Global::randomWorld)));
    }
    opacity = 255;
    position.x = Global::renderSize.x;
}

void Collectoon::Update(float dt, float WorldSpeed, bool isMoving) {
    if (isMoving) {
        position.x -= WorldSpeed * dt;
    }

    int w;

    SDL_QueryTexture(sprite, NULL, NULL, &w, NULL);

    int totalFrames = w / 32;
    if (totalFrames > 0) {
        currentFrame = (int)(timeleftdt * 12) % totalFrames;
    } else {
        currentFrame = 0;
    }


    if (!Katched) {
        timeleftdt += dt;
        position.y += cos((timeleftdt + id) * 12.0f) * 0.5f;
    } else {
        Vel_Y += 180.0f * dt;
        opacity -= 150.0f * dt;
        if (opacity <= 0.0f) opacity = 0.0f;
        position.y += Vel_Y * dt;
    }

    if (position.x < -164.0f) {
        Regenerate();
    }

    if (opacity <= 0.0f) {
        Regenerate();
    }

    collide.x = position.x;
    collide.y = position.y;
}

void Collectoon::Draw(SDL_Renderer *render, SDL_FPoint campoint) {

    SDL_Rect src = {
        32 * currentFrame, 0, 32, 32, 
    };

    SDL_FRect destin = {
        position.x - campoint.x,
        position.y - campoint.y,
        32 * 2,
        32 * 2,
    };


    SDL_SetTextureAlphaMod(sprite, opacity);

    SDL_RenderCopyExF(
        render, 
        sprite, 
        &src,
        &destin, 
        0, 
        NULL,
        SDL_FLIP_NONE
    );
    
}
