#ifndef TINY_UI_FONT_H
#define TINY_UI_FONT_H

// ===========================================================================
// UiFont.h  --  OWNER: MEMBER 6 (GUI)
//
// Tiny text-drawing helper built on the embedded 8x8 bitmap font. It uploads
// the font to one SDL texture and blits individual glyphs, so drawing text is
// cheap and no external font file is required.
// ===========================================================================

#include <SDL.h>
#include <string>

class BitmapFont {
public:
    BitmapFont();
    ~BitmapFont();

    bool init(SDL_Renderer* renderer);
    void shutdown();

    int glyphAdvance(int scale) const;      // horizontal advance in pixels
    int glyphHeight(int scale) const;       // glyph height in pixels
    int textWidth(const std::string& text, int scale) const;

    // Draws a single line. Newlines are ignored (use drawTextLines).
    void drawText(SDL_Renderer* renderer, int x, int y,
                  const std::string& text, int scale, SDL_Color color);

    // Draws text with wrapping at `maxWidth`; returns the y after the last line.
    int drawWrappedText(SDL_Renderer* renderer, int x, int y, int maxWidth,
                        const std::string& text, int scale, SDL_Color color);

private:
    SDL_Texture* atlas_;
    SDL_Renderer* renderer_;
};

#endif // TINY_UI_FONT_H
