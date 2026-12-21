#pragma once
#include "../../include/SDL2/SDL.h"

struct NinePatch {
    SDL_Texture* texture = nullptr;
    int texW = 0;
    int texH = 0;
    int left = 0;
    int right = 0;
    int top = 0;
    int bottom = 0;

    void Init(SDL_Texture* tex, int leftMargin, int rightMargin, int topMargin, int bottomMargin) {
        texture = tex;
        left = leftMargin;
        right = rightMargin;
        top = topMargin;
        bottom = bottomMargin;

        if (texture) {
            SDL_QueryTexture(texture, nullptr, nullptr, &texW, &texH);
        }
    }

    void Draw(SDL_Renderer* renderer, int x, int y, int w, int h) const {
        if (!texture || !renderer) return;
        if (w < left + right) w = left + right;
        if (h < top + bottom) h = top + bottom;

        int srcCenterW = texW - left - right;
        int srcCenterH = texH - top - bottom;
        int dstCenterW = w - left - right;
        int dstCenterH = h - top - bottom;

        int srcX[3] = { 0, left, texW - right };
        int srcY[3] = { 0, top, texH - bottom };
        int srcW[3] = { left, srcCenterW, right };
        int srcH[3] = { top, srcCenterH, bottom };

        int dstX[3] = { x, x + left, x + w - right };
        int dstY[3] = { y, y + top, y + h - bottom };
        int dstW[3] = { left, dstCenterW, right };
        int dstH[3] = { top, dstCenterH, bottom };

        for (int row = 0; row < 3; ++row) {
            if (srcH[row] <= 0 || dstH[row] <= 0) continue;

            for (int col = 0; col < 3; ++col) {
                if (srcW[col] <= 0 || dstW[col] <= 0) continue;

                SDL_Rect srcRect = { srcX[col], srcY[row], srcW[col], srcH[row] };
                SDL_Rect dstRect = { dstX[col], dstY[row], dstW[col], dstH[row] };
                SDL_RenderCopy(renderer, texture, &srcRect, &dstRect);
            }
        }
    }
};
