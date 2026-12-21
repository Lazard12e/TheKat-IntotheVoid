#pragma once
#include "../include/SDL2/SDL_events.h"
#include "../include/SDL2/SDL_gamecontroller.h"
#include <vector>

enum class swipeDir {
    Right, Up, Down, Left
};

struct FingerContext {
    SDL_FingerID id;
    SDL_Point pos;
    bool justPressed;
    bool justRelease;
};


class BetterInput {
public:

    static void update();

    class Keyboard {
    public:
        static bool onJustPressed(const SDL_Event &event, SDL_Scancode key);
        static bool onPressed(SDL_Scancode key);
        static bool onRelease(const SDL_Event &event, SDL_Scancode key);
        static bool onJustRelease(const SDL_Event &event, SDL_Scancode key);
    };

    class Mouse {
    public:
        static bool onJustPressed(const SDL_Event& event, Uint8 button);
        static bool onJustPressedwithPosition(const SDL_Event& event, Uint8 button, SDL_Point &mousepos);
        static bool onPressed(Uint8 button);
        static bool onPressedwithPosition(Uint8 button, SDL_Point &mousepos);
        static bool onRelease(const SDL_Event& event, Uint8 button);
        static bool onSwipe(const SDL_Event& event, Uint8 button, swipeDir swipe);
    };

    class Touch {
    public:

        static void handleEvent(const SDL_Event& event, int screenW, int screenH);
        static const std::vector<FingerContext>& getFingers();
        static const FingerContext* getFingerById(SDL_FingerID id);

        static bool onJustPressed(const SDL_Event& event);
        static bool onJustPressedwithPosition(const SDL_Event& event, SDL_Point &touchpos, int screenW, int screenH);
        static bool onPressed(const SDL_Event& event);
        static bool onPressedwithPosition(const SDL_Event& event, SDL_Point &touchpos, int screenW, int screenH);
        static bool onRelease(const SDL_Event& event);
        static bool onSwipe(const SDL_Event& event, swipeDir swipe, int screenW, int screenH);
    };

    class Gamepad {
    public:
        static bool onJustPressed(const SDL_Event& event, int controller, SDL_GameControllerButton button);
        static bool onPressed(int controller, SDL_GameControllerButton button);
        static bool onRelease(const SDL_Event& event, int controller, SDL_GameControllerButton button);
        static Sint16 getAxis(int controller, SDL_GameControllerAxis axis, Sint16 deadzone = 8000);
        static float getAxisNormalized(int controller, SDL_GameControllerAxis axis, Sint16 deadzone = 8000);
    };
};
