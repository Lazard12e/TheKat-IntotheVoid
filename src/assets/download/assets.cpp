#include "assets.h"
#include "../../plugins/JSON/json.hpp"
#include "../../include/SDL2/SDL_mixer.h"
#include "../../include/SDL2/SDL_image.h"
#include "../../Global.h"
#include <SDL2/SDL_render.h>
#include <string>

SDL_Texture* IMG_LoadNearest(SDL_Renderer* renderer, const char* file) {
    SDL_Texture* tex = IMG_LoadTexture(renderer, file);
    if (tex) SDL_SetTextureScaleMode(tex, SDL_ScaleModeNearest);
    return tex;
}

void Assets::LoadCurrent(SDL_Renderer *render, std::string JSONpath) {
    CurrentKat = "";

    #ifdef __ANDROID__
        CurrentKat = JSONpath;
    #else
        char* basePath = SDL_GetBasePath();
        if (basePath) {
            CurrentKat = std::string(basePath) + JSONpath;
            SDL_free(basePath);
        } else {
            CurrentKat = "src/" + JSONpath;
        }
    #endif

    SDL_RWops* fileOps = SDL_RWFromFile(CurrentKat.c_str(), "rb");
    if (!fileOps) {
        SDL_Log("Ah :( %s Not Found: %s", CurrentKat.c_str(), SDL_GetError());
        return;
    } else {
        SDL_Log("okey! %s Found it!", CurrentKat.c_str());
    }

    Sint64 fileSize = SDL_RWsize(fileOps);
    std::string fileBuffer(fileSize, '\0');
    SDL_RWread(fileOps, &fileBuffer[0], 1, fileSize);
    SDL_RWclose(fileOps);

    nlohmann::json data = nlohmann::json::parse(fileBuffer);

    // PLAYER

    std::string idle =        prefix + data["Animations"]["Normal"]["Idle"].get<std::string>();
    std::string walk =        prefix + data["Animations"]["Normal"]["Walk"].get<std::string>();
    std::string jump =        prefix + data["Animations"]["Normal"]["Jump"].get<std::string>();
    std::string fall =        prefix + data["Animations"]["Normal"]["Fall"].get<std::string>();
    std::string swim =        prefix + data["Animations"]["Normal"]["Swim"].get<std::string>();
    std::string damage =      prefix + data["Animations"]["Normal"]["Damage"].get<std::string>();

    PlayerAnim::idle                = IMG_LoadNearest(render, idle.c_str());
    PlayerAnim::walk                = IMG_LoadNearest(render, walk.c_str());
    PlayerAnim::jump                = IMG_LoadNearest(render, jump.c_str());
    PlayerAnim::fall                = IMG_LoadNearest(render, fall.c_str());
    PlayerAnim::swim                = IMG_LoadNearest(render, swim.c_str());
    PlayerAnim::damage              = IMG_LoadNearest(render, damage.c_str());

    std::string idleaske =   prefix + data["Animations"]["ASKE"]["Idle"].get<std::string>();
    std::string walkaske =   prefix + data["Animations"]["ASKE"]["Walk"].get<std::string>();
    std::string jumpaske =   prefix + data["Animations"]["ASKE"]["Jump"].get<std::string>();
    std::string fallaske =   prefix + data["Animations"]["ASKE"]["Fall"].get<std::string>();
    std::string swimaske =   prefix + data["Animations"]["ASKE"]["Swim"].get<std::string>();

    std::string gun =        prefix + data["Animations"]["Armors"][std::to_string(Global::data.CurrentArmor)].get<std::string>();

    PlayerAnim::ASKE::idle          = IMG_LoadNearest(render, idleaske.c_str());
    PlayerAnim::ASKE::walk          = IMG_LoadNearest(render, walkaske.c_str());
    PlayerAnim::ASKE::jump          = IMG_LoadNearest(render, jumpaske.c_str());
    PlayerAnim::ASKE::fall          = IMG_LoadNearest(render, fallaske.c_str());
    PlayerAnim::ASKE::swim          = IMG_LoadNearest(render, swimaske.c_str());

    PlayerAnim::ASKE::gun           = IMG_LoadNearest(render, gun.c_str());

    std::string shootsound = prefix + data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["sound"].get<std::string>();

    PlayerAnim::ASKE::sound         = Mix_LoadWAV(shootsound.c_str());

    if (!PlayerAnim::ASKE::gun) {
        SDL_Log("uhhhh: %s", SDL_GetError());
    }

    // UI ASKE

    std::string sight = prefix + "assets/Images/UI/Game/ASKE/sight.png";
    PlayerAnim::ASKE::sight = IMG_LoadNearest(render, sight.c_str());

    std::string sauceCN = prefix + "assets/Images/UI/Game/ASKE/sauce/sauce.png";
    PlayerAnim::ASKE::sauceCounter = IMG_LoadNearest(render, sauceCN.c_str());

    std::string sauceCA = prefix + "assets/Images/UI/Game/ASKE/sauce/sauceActive.png";
    PlayerAnim::ASKE::sauceCounterActive = IMG_LoadNearest(render, sauceCA.c_str());

    std::string counterB = prefix + "assets/Images/UI/Game/ASKE/bullets.png";
    PlayerAnim::ASKE::bulletCounter = IMG_LoadNearest(render, counterB.c_str());
    
    // Guns Data

    Global::ArmorData::name = data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["name"].get<std::string>();
    Global::ArmorData::size = data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["size"].get<float>();
    Global::ArmorData::bullets = data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["bullets"].get<float>();
    Global::ArmorData::cooldown = data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["cooldown"].get<float>();
    Global::ArmorData::canPressed = data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["canpress"].get<bool>();
    std::string ammo =              prefix + data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["ammo"].get<std::string>();

    auto& particleData = data["ARMOR_PROPERTYS"][std::to_string(Global::data.CurrentArmor)]["particles"];

    Global::ArmorData::Particles::active = particleData["active"].get<bool>();
    Global::ArmorData::Particles::fire   = particleData["fire"].get<bool>();
    Global::ArmorData::Particles::count  = particleData["count"].get<int>();

    if (!ammo.empty()) {
        Global::ArmorData::ammo = IMG_LoadNearest(render, ammo.c_str());
    } else {
        Global::ArmorData::ammo = nullptr;
    }

    if (!particleData["assets"].is_null()) {
        std::string assetsparticlearmor = prefix + particleData["assets"].get<std::string>();
        Global::ArmorData::Particles::assets = IMG_LoadNearest(render, assetsparticlearmor.c_str());
    } else {
        Global::ArmorData::Particles::assets = nullptr;
    }
}

void Assets::LoadAll(SDL_Renderer *render) {

    prefix = "";

#ifdef __ANDROID__
    prefix = "";
#else
    char* basePath = SDL_GetBasePath();
    if (basePath) {
        prefix = std::string(basePath);
        SDL_free(basePath);
    } else {
        prefix = "src/";
    }
#endif



    std::string iconpath = prefix + "assets/Images/Other/ico.png";
    
    icon = IMG_Load(iconpath.c_str());

    std::string logopath = prefix + "assets/Images/UI/logo.png";

    Logo = IMG_LoadNearest(render, logopath.c_str());

    // OBJECTS

    for (int i = 0; i < 8; i++) {
        std::string platpath = prefix + "assets/Images/Platforms/" + std::to_string(i + 1) + ".png";
        Platforms[i]                = IMG_LoadNearest(render, platpath.c_str());
    }

    for (int i = 0; i < 13; i++) {
        std::string collpath = prefix + "assets/Images/Collectoon/Food/" + std::to_string(i + 1) + ".png";
        Collectoon::Food[i]         = IMG_LoadNearest(render, collpath.c_str());
    }

    std::string aloy = prefix + "assets/Images/Collectoon/Aloy/aloy.png";
    Collectoon::Aloy                = IMG_LoadNearest(render, aloy.c_str());

    // UI

    std::string panel = prefix + "assets/Images/UI/Pan.png";
    std::string panelns = prefix + "assets/Images/UI/PannS.png";

    UI::Panel                       = IMG_LoadNearest(render, panel.c_str());
    UI::PanelNoScreen               = IMG_LoadNearest(render, panelns.c_str());

    std::string playpanel = prefix + "assets/Images/UI/Menu/new/play/play.png";
    std::string shoppanel = prefix + "assets/Images/UI/Menu/new/play/shop.png";
    std::string questpanel = prefix + "assets/Images/UI/Menu/new/play/quest.png";
    std::string advpanel = prefix + "assets/Images/UI/Menu/new/play/adv.png";
    std::string quitpanel = prefix + "assets/Images/UI/Menu/new/exit/exit.png";
    std::string playerbutton = prefix + "assets/Images/UI/Menu/player/player.png";
    std::string configbutton = prefix + "assets/Images/UI/Menu/conf/conf.png";

    UI::Menu::Play                  = IMG_LoadNearest(render, playpanel.c_str());
    UI::Menu::Shop                  = IMG_LoadNearest(render, shoppanel.c_str());
    UI::Menu::Quest                 = IMG_LoadNearest(render, questpanel.c_str());
    UI::Menu::Adv                   = IMG_LoadNearest(render, advpanel.c_str());
    UI::Menu::Players               = IMG_LoadNearest(render, playerbutton.c_str());
    UI::Menu::Conf                  = IMG_LoadNearest(render, configbutton.c_str());

    UI::Menu::Quit                  = IMG_LoadNearest(render, quitpanel.c_str());

    std::string panelppath = prefix + "assets/Images/UI/Game/pointpanel.png";
    std::string panelmpath = prefix + "assets/Images/UI/Game/multpanel.png";

    UI::Game::PanelPoints           = IMG_LoadNearest(render, panelppath.c_str());
    UI::Game::PanelMultip           = IMG_LoadNearest(render, panelmpath.c_str());

    std::string pause = prefix + "assets/Images/UI/Game/Pause/pause.png";
    std::string reset = prefix + "assets/Images/UI/Game/Pause/restart.png";
    std::string home = prefix + "assets/Images/UI/Game/Pause/home.png";

    UI::Game::Pause                 = IMG_LoadNearest(render, pause.c_str());
    UI::Game::Restart               = IMG_LoadNearest(render, reset.c_str());
    UI::Game::Home                  = IMG_LoadNearest(render, home.c_str());

    std::string statusp = prefix + "assets/Images/UI/Game/Status/panel.png";
    std::string liveroul = prefix + "assets/Images/UI/Game/Status/live.png";
    std::string durroul = prefix + "assets/Images/UI/Game/Status/dur.png";
    std::string enerroul = prefix + "assets/Images/UI/Game/Status/energy.png";

    UI::Game::Status::StatusPanel   = IMG_LoadNearest(render, statusp.c_str());
    UI::Game::Status::LiveRoulete   = IMG_LoadNearest(render, liveroul.c_str());
    UI::Game::Status::DurRoulete    = IMG_LoadNearest(render, durroul.c_str());
    UI::Game::Status::EnergyRoulete = IMG_LoadNearest(render, enerroul.c_str());

    std::string back = prefix + "assets/Images/Backgrounds/background.png";
    std::string backm = prefix + "assets/Images/Backgrounds/background2.png";
    Background                      = IMG_LoadNearest(render, back.c_str());
    BackgroundM                     = IMG_LoadNearest(render, backm.c_str());

    UI::Fonts::eas_analog           = prefix + "assets/Fonts/eas-vhs.ttf";
    UI::Fonts::monogram_ext         = prefix + "assets/Fonts/monogram-extended.ttf";
    UI::Fonts::uniex_mono           = prefix + "assets/Fonts/UnifontExMono.ttf";
    

    std::string fishoder = prefix + "assets/Images/Enemies/Fishoder/fishoder.png";
    Enemies::Fishoder::Normal       = IMG_LoadNearest(render, fishoder.c_str());

    std::string shadowner = prefix + "assets/Images/Enemies/Shadowner/shadowner.png";
    Enemies::Shadowner::Normal      = IMG_LoadNearest(render, shadowner.c_str());

    std::string spikader = prefix + "assets/Images/Enemies/Spikader/spikader.png";
    Enemies::Spikader::Normal       = IMG_LoadNearest(render, spikader.c_str());

    std::string waternormal = prefix + "assets/Images/Water/water.png";
    Water::Normal                   = IMG_LoadNearest(render, waternormal.c_str());

    // FX

    std::string explote = prefix + "assets/Images/Particles/Explotion.png";
    FX::Explotion = IMG_LoadNearest(render, explote.c_str());

    // SOUNDS AND MUSIC

    std::string music = prefix + "assets/Audio/Music/Music2.ogg";
    Musics::IntotheVoid = Mix_LoadMUS(music.c_str());
    if (!Musics::IntotheVoid) {
        SDL_Log("ah :( Mix_LoadMUS error: %s", Mix_GetError());
    }

    std::string menu = prefix + "assets/Audio/Music/Music1.ogg";
    Musics::Menu = Mix_LoadMUS(menu.c_str());
    if (!Musics::Menu) {
        SDL_Log("ah :( Mix_LoadMUS error: %s", Mix_GetError());
    }

    std::string burn = prefix + "assets/Audio/Music/Power1.ogg";
    Musics::Burnyan = Mix_LoadMUS(burn.c_str());
    if (!Musics::Burnyan) {
        SDL_Log("ah :( Mix_LoadMUS error: %s", Mix_GetError());
    }

    std::string damagesound = prefix + "assets/Audio/Sounds/damage.ogg";
    Sounds::Damage = Mix_LoadWAV(damagesound.c_str());

    std::string damagesoundenemie = prefix + "assets/Audio/Sounds/damageenemie.ogg";
    Sounds::DamageEnemie = Mix_LoadWAV(damagesoundenemie.c_str());

    std::string explotionsound = prefix + "assets/Audio/Sounds/explotion.ogg";
    Sounds::Explotion = Mix_LoadWAV(explotionsound.c_str());

    std::string katchedsound = prefix + "assets/Audio/Sounds/Food.ogg";
    Sounds::Katched = Mix_LoadWAV(katchedsound.c_str());

    std::string aloychedsound = prefix + "assets/Audio/Sounds/Aloy.ogg";
    Sounds::Aloyched = Mix_LoadWAV(aloychedsound.c_str());

}
