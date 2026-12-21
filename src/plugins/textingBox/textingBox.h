#pragma once
#include "../../include/SDL2/SDL.h"
#include "../../include/SDL2/SDL_FontCache.h"
#include "../betterInput/betterInput.h"
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_scancode.h>
#include <string>

struct TextBox {
    SDL_FRect box;
    std::string text;
    std::string placeholder;
    bool focused = false;
    size_t maxChars = 12;

    void handleEvent(const SDL_Event& event) {
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            SDL_FPoint click = {(float)event.button.x, (float)event.button.y};
            bool inside = SDL_PointInFRect(&click, &box);
            if (inside && !focused) {
                focused = true;
                SDL_StartTextInput();
            } else if (!inside && focused) {
                focused = false;
                SDL_StopTextInput();
            }
        }

        if (!focused) return;

        if (event.type == SDL_TEXTINPUT) if (text.length() < maxChars) text += event.text.text;
        
        
        if (BetterInput::Keyboard::onJustPressed(event, SDL_SCANCODE_BACKSPACE) && !text.empty()) {
            text.pop_back();
        } else if (BetterInput::Keyboard::onJustPressed(event, SDL_SCANCODE_RETURN)) {
            focused = false;
            SDL_StopTextInput();
        }
        
    }

    void draw(SDL_Renderer* render, FC_Font* font) {
        SDL_SetRenderDrawColor(render, 20, 20, 25, 230);
        SDL_RenderFillRectF(render, &box);

        if (focused) SDL_SetRenderDrawColor(render, 100, 220, 80, 255);
        else SDL_SetRenderDrawColor(render, 120, 120, 130, 255);
        SDL_RenderDrawRectF(render, &box);

        std::string display = text.empty() && !focused ? placeholder : text;
        if (focused && (SDL_GetTicks() / 500) % 2 == 0) display += "_";

        SDL_Color color = text.empty() && !focused ? SDL_Color{140, 140, 140, 255} : SDL_Color{255, 255, 255, 255};
        FC_DrawColor(font, render, box.x + 12.0f, box.y + 10.0f, color, "%s", display.c_str());
    }
};
