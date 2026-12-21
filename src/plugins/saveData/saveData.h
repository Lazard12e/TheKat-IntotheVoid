#pragma once

#include "../../include/SDL2/SDL.h"
#include <string>
#include "../../Global.h"

class Save {
    private:
        static std::string getPath();
    public:

        static void saveData(Data data);
        static Data loadData();
};