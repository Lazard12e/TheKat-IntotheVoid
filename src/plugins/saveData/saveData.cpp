#include "saveData.h"
#include <cstddef>
#include <string>

std::string Save::getPath() {
    char* basePath = SDL_GetPrefPath("Darbox", "TheKatITV");
    std::string path = basePath ? std::string(basePath) + "save.dat" : "save.dat";
    if (basePath) SDL_free(basePath);
    return path;
}

void Save::saveData(Data data) {
    SDL_RWops* save = SDL_RWFromFile(getPath().c_str(), "wb");
    if (save) {
        SDL_RWwrite(save, &data, sizeof(Data), 1);
        SDL_RWclose(save);
    }
}

Data Save::loadData() {
    Data data = {0, 0, 1};
    SDL_RWops* load = SDL_RWFromFile(getPath().c_str(), "rb");
    if (load) {
        size_t read = SDL_RWread(load, &data, sizeof(Data), 1);
        SDL_RWclose(load);
        if (!read) {
            data = {0, 0, 1};
        }
    }
    return data;
}