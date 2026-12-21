#include "betterInput.h"
#include "../../include/SDL2/SDL_touch.h"
#include <algorithm>
#include <cstring>
#include <cmath>
#include <vector>

static Uint8 prev_keystate[SDL_NUM_SCANCODES] = {0};
static bool keystate_init = false;
static Uint32 prev_mousestate = 0;
std::vector<FingerContext> active_fingers;

static Uint8 curr_pad[SDL_CONTROLLER_BUTTON_MAX] = {0};
static Uint8 prev_pad[SDL_CONTROLLER_BUTTON_MAX] = {0};

static Uint32 curr_mouse = 0;
static Uint32 prev_mouse = 0;
static SDL_Point curr_mouse_pos = {0, 0};

void BetterInput::update() {
    std::memcpy(prev_pad, curr_pad, sizeof(curr_pad));
    prev_mouse = curr_mouse;
    curr_mouse = SDL_GetMouseState(&curr_mouse_pos.x, &curr_mouse_pos.y);

    active_fingers.erase(
        std::remove_if(active_fingers.begin(), active_fingers.end(),
            [](const FingerContext& f) { return f.justRelease; }),
        active_fingers.end()
    );

    for (auto& f : active_fingers) {
        f.justPressed = false;
    }

    SDL_GameController* pad = SDL_GameControllerFromInstanceID(0);
    if (pad != nullptr) {
        for (int i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++) {
            curr_pad[i] = SDL_GameControllerGetButton(pad, (SDL_GameControllerButton)i);
        }
    }
}

// --- Keyboard ---
bool BetterInput::Keyboard::onJustPressed(const SDL_Event &event, SDL_Scancode key) {
    const Uint8* current_keystate = SDL_GetKeyboardState(NULL);

    if (!keystate_init) {
        std::memcpy(prev_keystate, current_keystate, SDL_NUM_SCANCODES);
        keystate_init = true;
    }

    bool pressed = (current_keystate[key] == 1) && (prev_keystate[key] == 0);
    prev_keystate[key] = current_keystate[key];

    return pressed;
}

bool BetterInput::Keyboard::onPressed(SDL_Scancode key) {
    const Uint8* keystate = SDL_GetKeyboardState(NULL);
    return keystate[key] == 1;
}

bool BetterInput::Keyboard::onRelease(const SDL_Event &event, SDL_Scancode key) {
    if (event.type == SDL_KEYUP) {
        if (event.key.keysym.scancode == key) {
            return true;
        }
    }
    return false;
}

bool BetterInput::Keyboard::onJustRelease(const SDL_Event &event, SDL_Scancode key) {
    if (event.type == SDL_KEYUP && event.key.repeat == 0) {
        if (event.key.keysym.scancode == key) {
            return true;
        }
    }
    return false;
}

// --- Mouse ---
bool BetterInput::Mouse::onJustPressed(const SDL_Event &event, Uint8 button) {
    Uint32 mask = SDL_BUTTON(button);
    return (curr_mouse & mask) && !(prev_mouse & mask);
}

bool BetterInput::Mouse::onJustPressedwithPosition(const SDL_Event &event, Uint8 button, SDL_Point &mousepos) {
    mousepos = curr_mouse_pos;
    Uint32 mask = SDL_BUTTON(button);
    return (curr_mouse & mask) && !(prev_mouse & mask);
}

bool BetterInput::Mouse::onPressed(Uint8 button) {
    Uint32 buttonsState = SDL_GetMouseState(NULL, NULL);

    if (button == SDL_BUTTON_LEFT)   return (buttonsState & SDL_BUTTON_LMASK);
    if (button == SDL_BUTTON_RIGHT)  return (buttonsState & SDL_BUTTON_RMASK);
    if (button == SDL_BUTTON_MIDDLE) return (buttonsState & SDL_BUTTON_MMASK);

    return false;
}

bool BetterInput::Mouse::onPressedwithPosition(Uint8 button, SDL_Point &mousepos) {
    Uint32 buttonsState = SDL_GetMouseState(&mousepos.x, &mousepos.y);

    if (button == SDL_BUTTON_LEFT)   return (buttonsState & SDL_BUTTON_LMASK);
    if (button == SDL_BUTTON_RIGHT)  return (buttonsState & SDL_BUTTON_RMASK);
    if (button == SDL_BUTTON_MIDDLE) return (buttonsState & SDL_BUTTON_MMASK);

    return false;
}

bool BetterInput::Mouse::onRelease(const SDL_Event &event, Uint8 button) {
    if (event.type == SDL_MOUSEBUTTONUP) {
        if (event.button.button == button) {
            return true;
        }
    }
    return false;
}

bool BetterInput::Mouse::onSwipe(const SDL_Event& event, Uint8 button, swipeDir swipe) {
    static SDL_Point start[4] = { {0, 0}, {0, 0}, {0, 0}, {0, 0} };
    static bool isSwiping[4] = { false, false, false, false };

    int dirIdx = static_cast<int>(swipe);
    int mouseX, mouseY;
    Uint32 buttonsState = SDL_GetMouseState(&mouseX, &mouseY);

    Uint32 mask = 0;
    if (button == SDL_BUTTON_LEFT)   mask = SDL_BUTTON_LMASK;
    if (button == SDL_BUTTON_RIGHT)  mask = SDL_BUTTON_RMASK;
    if (button == SDL_BUTTON_MIDDLE) mask = SDL_BUTTON_MMASK;

    bool isDown = (buttonsState & mask) != 0;

    if (isDown && !isSwiping[dirIdx]) {
        start[dirIdx] = { mouseX, mouseY };
        isSwiping[dirIdx] = true;
        return false;
    }

    if (!isDown && isSwiping[dirIdx]) {
        isSwiping[dirIdx] = false;

        int dx = mouseX - start[dirIdx].x;
        int dy = mouseY - start[dirIdx].y;
        int minDistance = 50;

        if (std::abs(dx) > std::abs(dy)) {
            if (std::abs(dx) > minDistance) {
                if (dx > 0 && swipe == swipeDir::Right) return true;
                if (dx < 0 && swipe == swipeDir::Left)  return true;
            }
        } else {
            if (std::abs(dy) > minDistance) {
                if (dy > 0 && swipe == swipeDir::Down) return true;
                if (dy < 0 && swipe == swipeDir::Up)   return true;
            }
        }
    }

    return false;
}

// --- Touch ---
void BetterInput::Touch::handleEvent(const SDL_Event& event, int screenW, int screenH) {
#ifdef __vita__
    if (event.tfinger.touchId != 0) return;
#endif

    if (event.type == SDL_FINGERDOWN) {
        int x = static_cast<int>(event.tfinger.x * screenW);
        int y = static_cast<int>(event.tfinger.y * screenH);

        for (auto& f : active_fingers) {
            if (f.id == event.tfinger.fingerId) {
                f.pos = {x, y};
                f.justPressed = true;
                f.justRelease = false;
                return;
            }
        }
        active_fingers.push_back({event.tfinger.fingerId, {x, y}, true, false});
    }
    else if (event.type == SDL_FINGERMOTION) {
        for (auto& f : active_fingers) {
            if (f.id == event.tfinger.fingerId) {
                f.pos.x = static_cast<int>(event.tfinger.x * screenW);
                f.pos.y = static_cast<int>(event.tfinger.y * screenH);
                break;
            }
        }
    }
    else if (event.type == SDL_FINGERUP) {
        for (auto& f : active_fingers) {
            if (f.id == event.tfinger.fingerId) {
                f.pos.x = static_cast<int>(event.tfinger.x * screenW);
                f.pos.y = static_cast<int>(event.tfinger.y * screenH);
                f.justRelease = true;
                break;
            }
        }
    }
}

const std::vector<FingerContext>& BetterInput::Touch::getFingers() {
    return active_fingers;
}

const FingerContext* BetterInput::Touch::getFingerById(SDL_FingerID id) {
    for (const auto& f : active_fingers) {
        if (f.id == id && !f.justRelease) {
            return &f;
        }
    }
    return nullptr;
}


bool BetterInput::Touch::onJustPressed(const SDL_Event &event) {
    for (const auto& f : active_fingers)
    if (f.justPressed) return true;

    return false;
}

bool BetterInput::Touch::onJustPressedwithPosition(const SDL_Event &event, SDL_Point &touchpos, int screenW, int screenH) {
    for (const auto& f : active_fingers) {
        if (f.justPressed) {
            touchpos = f.pos;
            return true;
        }
    }
    return false;
}

bool BetterInput::Touch::onPressed(const SDL_Event &event) {
    for (const auto& f : active_fingers) {
        if (!f.justRelease) return true;
    }
    return false;
}

bool BetterInput::Touch::onPressedwithPosition(const SDL_Event &event, SDL_Point &touchpos, int screenW, int screenH) {
    for (const auto& f : active_fingers) {
        if (!f.justRelease) {
            touchpos = f.pos;
            return true;
        }
    }
    return false;
}

bool BetterInput::Touch::onRelease(const SDL_Event &event) {
#ifdef __vita__
    if (event.tfinger.touchId != 0) return false;
#endif
    return event.type == SDL_FINGERUP;
}

SDL_Point touchpos;

bool BetterInput::Touch::onSwipe(const SDL_Event& event, swipeDir swipe, int screenW, int screenH) {
    static SDL_Point start[4] = { {0, 0}, {0, 0}, {0, 0}, {0, 0} };
    static bool isSwiping[4] = { false, false, false, false };

#ifdef __vita__
    if (event.tfinger.touchId != 0) return false;
#endif

    int dirIdx = static_cast<int>(swipe);

    touchpos.x = static_cast<int>(event.tfinger.x * screenW);
    touchpos.y = static_cast<int>(event.tfinger.y * screenH);

    if (event.type == SDL_FINGERDOWN && !isSwiping[dirIdx]) {
        start[dirIdx] = touchpos;
        isSwiping[dirIdx] = true;
        return false;
    }

    if (event.type == SDL_FINGERUP && isSwiping[dirIdx]) {
        isSwiping[dirIdx] = false;

        int dx = touchpos.x - start[dirIdx].x;
        int dy = touchpos.y - start[dirIdx].y;
        int minDistance = 50;

        if (std::abs(dx) > std::abs(dy)) {
            if (std::abs(dx) > minDistance) {
                if (dx > 0 && swipe == swipeDir::Right) return true;
                if (dx < 0 && swipe == swipeDir::Left)  return true;
            }
        } else {
            if (std::abs(dy) > minDistance) {
                if (dy > 0 && swipe == swipeDir::Down) return true;
                if (dy < 0 && swipe == swipeDir::Up)   return true;
            }
        }
    }

    return false;
}

// --- Gamepad ---
bool BetterInput::Gamepad::onJustPressed(const SDL_Event &event, int controller, SDL_GameControllerButton button) {
    return (curr_pad[button] == 1) && (prev_pad[button] == 0);
}

bool BetterInput::Gamepad::onPressed(int controller, SDL_GameControllerButton button) {
    return curr_pad[button] == 1;
}

bool BetterInput::Gamepad::onRelease(const SDL_Event &event, int controller, SDL_GameControllerButton button) {
    if (event.type == SDL_CONTROLLERBUTTONUP) {
        if (event.cbutton.which == controller && event.cbutton.button == button) {
            return true;
        }
    }
    return false;
}

Sint16 BetterInput::Gamepad::getAxis(int controller, SDL_GameControllerAxis axis, Sint16 deadzone) {
    SDL_GameController* pad = SDL_GameControllerFromInstanceID(controller);
    if (pad == nullptr) return 0;

    Sint16 val = SDL_GameControllerGetAxis(pad, axis);
    return (std::abs(val) < deadzone) ? 0 : val;
}

float BetterInput::Gamepad::getAxisNormalized(int controller, SDL_GameControllerAxis axis, Sint16 deadzone) {
    return static_cast<float>(getAxis(controller, axis, deadzone)) / 32767.0f;
}

