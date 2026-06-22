# Post War

A turn-based, hexagonal-grid war strategy game (originally *bryjstudios*), written
in C++ with SDL. Two players battle over a hex map with soldiers, tanks,
helicopters and resources, including TCP networked multiplayer.

Originally built against **SDL 1.2** (end-of-life). It has been migrated to
**SDL2** so it builds on any modern Unix-like system (Linux and macOS).

## Dependencies

SDL2 plus its satellite libraries: `SDL2`, `SDL2_image`, `SDL2_ttf`,
`SDL2_mixer`, `SDL2_net`.

**Debian / Ubuntu**
```sh
sudo apt install build-essential \
    libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev libsdl2-net-dev
```

**Fedora**
```sh
sudo dnf install gcc-c++ make \
    SDL2-devel SDL2_image-devel SDL2_ttf-devel SDL2_mixer-devel SDL2_net-devel
```

**macOS (Homebrew)**
```sh
brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer sdl2_net
```

## Build & run

```sh
make
./PostWar      # run from the repository root — asset paths are relative
```

`make clean` removes the build artifacts.

## Notes on the SDL2 port

- The SDL 1.2 "screen surface + `SDL_Flip`" model is emulated on top of an SDL2
  window surface. The compatibility shims (`SDL_Flip`, `SDL_DisplayFormat*`,
  `SDL_SetAlpha`, `SDL_UpdateRect`, and the `SDL_SRCALPHA`/`SDL_SRCCOLORKEY`
  constants) live in [`include/sdl_compat.h`](include/sdl_compat.h) and
  [`source/features/RenderWorld/video.cpp`](source/features/RenderWorld/video.cpp).
  The Makefile force-includes that header into every translation unit.
- The SDL 1.2 version waited for the opponent's network turn by polling SDL
  input on a **background thread** while the main thread blocked on a socket
  read. SDL requires event handling on the main thread (enforced on macOS, and
  by SDL3 via sdl2-compat), so that crashed with
  *"nextEventMatchingMask should only be called from the Main Thread!"*.
  This was rewritten (`espera_jogada` in `fase1.cpp`) to wait on the **main
  thread** using a non-blocking `SDLNet_SocketSet` poll, so input is pumped
  where SDL expects it. No game threads remain.
