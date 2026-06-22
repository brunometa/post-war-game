#ifndef SDL_COMPAT_H
#define SDL_COMPAT_H

// SDL 1.2 -> SDL 2 compatibility shim for Post War.
//
// Post War was written against SDL 1.2 (single "screen" surface presented with
// SDL_Flip). SDL 1.2 is end-of-life and does not build on modern Linux/macOS.
// This header re-creates the handful of removed SDL 1.2 entry points on top of
// SDL2 so the rest of the game compiles unchanged. The implementations live in
// source/features/RenderWorld/video.cpp.
//
// This header is force-included into every translation unit by the Makefile
// (`-include include/sdl_compat.h`), so the shims are visible everywhere.

#include <SDL.h>

// The single application window, created in setup_window() (video.cpp).
extern SDL_Window *g_window;

// SDL 1.2 rendered to one "screen" surface and presented it with SDL_Flip().
// In SDL2 we draw to the window surface and present with
// SDL_UpdateWindowSurface(). The `screen` argument is ignored.
int SDL_Flip(SDL_Surface *screen);

// SDL_UpdateRect() was removed in SDL2; present the whole window surface.
void SDL_UpdateRect(SDL_Surface *screen, Sint32 x, Sint32 y, Uint32 w, Uint32 h);

// The SDL_DisplayFormat* helpers were removed in SDL2; convert to a 32-bit
// format instead (ARGB for the alpha variant).
SDL_Surface *SDL_DisplayFormat(SDL_Surface *surface);
SDL_Surface *SDL_DisplayFormatAlpha(SDL_Surface *surface);

// SDL_SetAlpha() was replaced by per-surface alpha mod + blend mode in SDL2.
// The legacy flags argument is ignored.
int SDL_SetAlpha(SDL_Surface *surface, Uint32 flag, Uint8 alpha);

// Surface flags removed in SDL2 but still referenced by the game code.
#ifndef SDL_SRCALPHA
#define SDL_SRCALPHA 0
#endif
#ifndef SDL_SRCCOLORKEY
#define SDL_SRCCOLORKEY SDL_TRUE
#endif

#endif // SDL_COMPAT_H
