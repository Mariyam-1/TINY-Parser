// ===========================================================================
// TreeRenderer.cpp  --  OWNER: MEMBER 6 (GUI)
//
// Generic syntax-tree renderer. It consumes the ASTNode tree produced by the
// parser, measures every subtree, lays the nodes out top-down, and draws boxes
// plus parent/child connectors. No parser knowledge is required here.
// ===========================================================================

#include "TreeRenderer.h"

#include <algorithm>
#include <string>
#include <vector>

namespace {

const int kScale = 2;
const int kPadX = 10;
const int kPadY = 7;
const int kSiblingGap = 18;
const int kLevelGap = 30;
const int kMargin = 16;

struct LayoutNode {
    const ASTNode* node = nullptr;
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int subtreeX = 0;
    int subtreeW = 0;
    std::vector<LayoutNode> children;
};

int measure(LayoutNode& layout, BitmapFont& font) {
    const std::string label = nodeLabel(layout.node);
    layout.w = font.textWidth(label, kScale) + 2 * kPadX;
    layout.h = font.glyphHeight(kScale) + 2 * kPadY;

    int childTotal = 0;
    for (const ASTNode* child : layout.node->children) {
        if (child == nullptr) {
            continue;
        }
        layout.children.emplace_back();
        layout.children.back().node = child;
        childTotal += measure(layout.children.back(), font);
    }
    if (!layout.children.empty()) {
        childTotal += kSiblingGap * (static_cast<int>(layout.children.size()) - 1);
    }

    layout.subtreeW = std::max(layout.w, childTotal);
    return layout.subtreeW;
}

void place(LayoutNode& layout, int left, int depth, int levelHeight) {
    layout.subtreeX = left;
    layout.y = kMargin + depth * levelHeight;
    layout.x = left + (layout.subtreeW - layout.w) / 2;

    if (layout.children.empty()) {
        return;
    }

    int childTotal = 0;
    for (const LayoutNode& child : layout.children) {
        childTotal += child.subtreeW;
    }
    childTotal += kSiblingGap * (static_cast<int>(layout.children.size()) - 1);

    int cursor = left + (layout.subtreeW - childTotal) / 2;
    for (LayoutNode& child : layout.children) {
        place(child, cursor, depth + 1, levelHeight);
        cursor += child.subtreeW + kSiblingGap;
    }
}

void collectExtent(const LayoutNode& layout, int& contentW, int& contentH) {
    contentW = std::max(contentW, layout.subtreeX + layout.subtreeW);
    contentH = std::max(contentH, layout.y + layout.h);
    for (const LayoutNode& child : layout.children) {
        collectExtent(child, contentW, contentH);
    }
}

void drawConnectors(SDL_Renderer* renderer, const LayoutNode& layout,
                    int originX, int originY, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    const int parentX = originX + layout.x + layout.w / 2;
    const int parentY = originY + layout.y + layout.h;

    for (const LayoutNode& child : layout.children) {
        const int childX = originX + child.x + child.w / 2;
        const int childY = originY + child.y;
        SDL_RenderDrawLine(renderer, parentX, parentY, childX, childY);
        drawConnectors(renderer, child, originX, originY, color);
    }
}

void drawNodeBoxes(SDL_Renderer* renderer, BitmapFont& font,
                   const LayoutNode& layout, int originX, int originY) {
    SDL_Rect box = { originX + layout.x, originY + layout.y, layout.w, layout.h };

    SDL_Color fill = { 236, 240, 248, 255 };
    SDL_Color border = { 86, 100, 128, 255 };
    if (layout.node->children.empty()) {
        fill = SDL_Color{ 228, 244, 234, 255 };
        border = SDL_Color{ 70, 140, 96, 255 };
    }

    SDL_SetRenderDrawColor(renderer, fill.r, fill.g, fill.b, fill.a);
    SDL_RenderFillRect(renderer, &box);
    SDL_SetRenderDrawColor(renderer, border.r, border.g, border.b, border.a);
    SDL_RenderDrawRect(renderer, &box);

    const std::string label = nodeLabel(layout.node);
    const int textW = font.textWidth(label, kScale);
    const int textH = font.glyphHeight(kScale);
    font.drawText(renderer, box.x + (box.w - textW) / 2,
                  box.y + (box.h - textH) / 2, label, kScale,
                  SDL_Color{ 38, 42, 52, 255 });

    for (const LayoutNode& child : layout.children) {
        drawNodeBoxes(renderer, font, child, originX, originY);
    }
}

} // namespace

void renderSyntaxTree(SDL_Renderer* renderer,
                      BitmapFont& font,
                      const ASTNode* root,
                      const SDL_Rect& area,
                      int scrollX,
                      int scrollY) {
    if (renderer == nullptr) {
        return;
    }

    SDL_Rect clip = area;
    SDL_RenderSetClipRect(renderer, &clip);

    SDL_SetRenderDrawColor(renderer, 250, 250, 252, 255);
    SDL_RenderFillRect(renderer, &area);

    SDL_SetRenderDrawColor(renderer, 228, 230, 236, 255);
    const int grid = 24;
    for (int x = area.x; x < area.x + area.w; x += grid) {
        for (int y = area.y; y < area.y + area.h; y += grid) {
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }

    if (root == nullptr) {
        const std::string message = "No syntax tree yet.";
        const int textW = font.textWidth(message, kScale);
        font.drawText(renderer, area.x + (area.w - textW) / 2,
                      area.y + area.h / 2, message, kScale,
                      SDL_Color{ 120, 124, 134, 255 });
        SDL_RenderSetClipRect(renderer, nullptr);
        return;
    }

    LayoutNode layout;
    layout.node = root;
    measure(layout, font);

    const int levelHeight = layout.h + kLevelGap;
    place(layout, kMargin, 0, levelHeight);

    int contentW = 0;
    int contentH = 0;
    collectExtent(layout, contentW, contentH);
    contentW += kMargin;
    contentH += kMargin;

    const int maxScrollX = std::max(0, contentW - area.w);
    const int maxScrollY = std::max(0, contentH - area.h);
    scrollX = std::max(0, std::min(scrollX, maxScrollX));
    scrollY = std::max(0, std::min(scrollY, maxScrollY));

    const int offsetX = (contentW <= area.w) ? (area.w - contentW) / 2 : -scrollX;
    const int offsetY = (contentH <= area.h) ? (area.h - contentH) / 2 : -scrollY;
    const int originX = area.x + offsetX;
    const int originY = area.y + offsetY;

    drawConnectors(renderer, layout, originX, originY,
                   SDL_Color{ 150, 156, 170, 255 });
    drawNodeBoxes(renderer, font, layout, originX, originY);

    SDL_RenderSetClipRect(renderer, nullptr);
}
