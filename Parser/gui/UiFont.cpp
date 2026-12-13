#include "UiFont.h"

#include "Font8x8Data.h"

#include <algorithm>
#include <cstring>
#include <vector>

BitmapFont::BitmapFont() : atlas_(nullptr), renderer_(nullptr) {}

BitmapFont::~BitmapFont() {
    shutdown();
}

bool BitmapFont::init(SDL_Renderer* renderer) {
    shutdown();
    if (renderer == nullptr) {
        return false;
    }
    renderer_ = renderer;

    const int glyphW = 8;
    const int glyphH = 8;
    const int atlasW = 128 * glyphW;

    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(
        0, atlasW, glyphH, 32, SDL_PIXELFORMAT_ARGB8888);
    if (surface == nullptr) {
        return false;
    }

    SDL_LockSurface(surface);
    Uint32* pixels = static_cast<Uint32*>(surface->pixels);
    const int pitch = surface->pitch / static_cast<int>(sizeof(Uint32));
    for (int glyph = 0; glyph < 128; ++glyph) {
        for (int row = 0; row < glyphH; ++row) {
            const unsigned char bits = kFont8x8[glyph][row];
            for (int col = 0; col < glyphW; ++col) {
                const bool on = (bits & (1u << col)) != 0;
                pixels[row * pitch + glyph * glyphW + col] =
                    on ? 0xFFFFFFFFu : 0x00000000u;
            }
        }
    }
    SDL_UnlockSurface(surface);

    atlas_ = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (atlas_ == nullptr) {
        renderer_ = nullptr;
        return false;
    }
    SDL_SetTextureBlendMode(atlas_, SDL_BLENDMODE_BLEND);
    return true;
}

void BitmapFont::shutdown() {
    if (atlas_ != nullptr) {
        SDL_DestroyTexture(atlas_);
        atlas_ = nullptr;
    }
    renderer_ = nullptr;
}

int BitmapFont::glyphAdvance(int scale) const {
    return 8 * std::max(1, scale);
}

int BitmapFont::glyphHeight(int scale) const {
    return 8 * std::max(1, scale);
}

int BitmapFont::textWidth(const std::string& text, int scale) const {
    return static_cast<int>(text.size()) * glyphAdvance(scale);
}

void BitmapFont::drawText(SDL_Renderer* renderer, int x, int y,
                          const std::string& text, int scale, SDL_Color color) {
    if (atlas_ == nullptr || renderer == nullptr) {
        return;
    }
    scale = std::max(1, scale);
    const int advance = glyphAdvance(scale);
    const int size = glyphHeight(scale);
    SDL_SetTextureColorMod(atlas_, color.r, color.g, color.b);
    SDL_SetTextureAlphaMod(atlas_, color.a);

    int cursor = x;
    for (unsigned char ch : text) {
        if (ch == '\n') {
            continue;
        }
        if (ch >= 32 && ch < 127) {
            SDL_Rect src = { static_cast<int>(ch) * 8, 0, 8, 8 };
            SDL_Rect dst = { cursor, y, size, size };
            SDL_RenderCopy(renderer, atlas_, &src, &dst);
        }
        cursor += advance;
    }
}

int BitmapFont::drawWrappedText(SDL_Renderer* renderer, int x, int y, int maxWidth,
                                const std::string& text, int scale, SDL_Color color) {
    scale = std::max(1, scale);
    const int advance = glyphAdvance(scale);
    const int lineHeight = glyphHeight(scale) + 6;
    const int maxCols = std::max(1, maxWidth / std::max(1, advance));

    int cursorY = y;
    size_t i = 0;
    while (i < text.size()) {
        // Explicit newline.
        if (text[i] == '\n') {
            cursorY += lineHeight;
            ++i;
            continue;
        }
        // Take up to maxCols characters, but try to break on a space.
        size_t end = std::min(text.size(), i + static_cast<size_t>(maxCols));
        size_t breakAt = end;
        if (end < text.size()) {
            for (size_t k = end; k > i; --k) {
                if (text[k - 1] == ' ') {
                    breakAt = k - 1;
                    break;
                }
            }
        }
        std::string line = text.substr(i, breakAt - i);
        drawText(renderer, x, cursorY, line, scale, color);
        cursorY += lineHeight;
        i = breakAt;
        while (i < text.size() && text[i] == ' ') {
            ++i;
        }
    }
    return cursorY;
}
