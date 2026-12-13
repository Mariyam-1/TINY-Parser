#ifndef TINY_TREE_RENDERER_H
#define TINY_TREE_RENDERER_H

// ===========================================================================
// TreeRenderer.h  --  OWNER: MEMBER 6 (GUI), with integration help from Member 4
//
// Draws the AST produced by the parser inside `area`. This module consumes the
// shared ASTNode directly; it must never build a second tree representation.
//
// The generic recursive layout (node boxes, connector lines, centring,
// clamping and scrolling) is provided. Member 6 owns any visual tuning.
// ===========================================================================

#include <SDL.h>

#include "AST.h"
#include "UiFont.h"

// Renders `root` inside `area`. `scrollX` / `scrollY` are the current view
// offsets (in pixels) controlled by the GUI.
void renderSyntaxTree(SDL_Renderer* renderer,
                      BitmapFont& font,
                      const ASTNode* root,
                      const SDL_Rect& area,
                      int scrollX,
                      int scrollY);

#endif // TINY_TREE_RENDERER_H
