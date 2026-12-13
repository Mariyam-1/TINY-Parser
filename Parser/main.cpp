// ===========================================================================
// Parser/main.cpp  --  integration entry point (Member 1 + Member 6)
//
// The desktop executable is GUI-only, as required by the assignment.
// All parser work is reachable through the GUI's Parse button.
//
// SDL.h is included here on purpose: on Windows it renames main() to SDL_main,
// which SDL2main's WinMain calls. On Linux the macro has no effect.
// ===========================================================================

#include <SDL.h>

#include "gui/GuiApp.h"

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    return runGui();
}
