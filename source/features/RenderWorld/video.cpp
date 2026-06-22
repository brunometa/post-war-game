// Autor: Edson Alves
// Data: 26/12/2012
// e-mail: edsonalves@unb.br
//
// Migrado de SDL 1.2 para SDL2 (janela + superficie da janela).
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <SDL_thread.h>
#include "video.h"
#include <SDL_net.h>

using namespace std;

int red, green, blue ;

// Janela unica da aplicacao (SDL2). Declarada em include/sdl_compat.h.
SDL_Window *g_window = NULL;

// ---------------------------------------------------------------------------
// Shims de compatibilidade SDL 1.2 -> SDL2 (ver include/sdl_compat.h)
// ---------------------------------------------------------------------------
int SDL_Flip(SDL_Surface * /*screen*/)
{
	if (g_window)
		return SDL_UpdateWindowSurface(g_window);
	return -1;
}

void SDL_UpdateRect(SDL_Surface * /*screen*/, Sint32, Sint32, Uint32, Uint32)
{
	if (g_window)
		SDL_UpdateWindowSurface(g_window);
}

SDL_Surface *SDL_DisplayFormat(SDL_Surface *surface)
{
	return SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGB888, 0);
}

SDL_Surface *SDL_DisplayFormatAlpha(SDL_Surface *surface)
{
	return SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_ARGB8888, 0);
}

int SDL_SetAlpha(SDL_Surface *surface, Uint32 /*flag*/, Uint8 alpha)
{
	SDL_SetSurfaceBlendMode(surface, SDL_BLENDMODE_BLEND);
	return SDL_SetSurfaceAlphaMod(surface, alpha);
}

// ---------------------------------------------------------------------------

void init_sdl()
{
	red = 255;
	green = blue = 0;

	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
	{
		cerr << "Erro na inicializacao da SDL: " << SDL_GetError() << endl;
		exit(-1);
	}

	if (TTF_Init() != 0)
	{
		fprintf(stderr, "Erro na inicializacao da SDL_ttf: %s\n", TTF_GetError());
		exit(0);
	}

	SDLNet_Init();

	atexit(SDL_Quit);
}

void setup_window()
{
	const string appName = "Post War";
	const string resourcesDirectory = "source/features/RenderWorld/images/";
	const string iconPath = resourcesDirectory + "icon.bmp";

	g_window = SDL_CreateWindow(appName.c_str(),
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		1208, 680, SDL_WINDOW_SHOWN);

	if (!g_window)
	{
		cerr << "Nao foi possivel criar a janela: " << SDL_GetError() << endl;
		exit(-2);
	}

	SDL_Surface *icon = SDL_LoadBMP(iconPath.c_str());
	if (icon)
	{
		SDL_SetWindowIcon(g_window, icon);
		SDL_FreeSurface(icon);
	}
}

SDL_Surface * setup_video()
{
	// Em SDL2 a "screen" da SDL 1.2 vira a superficie da janela. Como a janela
	// nao e redimensionavel, este ponteiro permanece valido durante todo o jogo.
	SDL_Surface *screen = SDL_GetWindowSurface(g_window);

	if (!screen)
	{
		cerr << "Nao foi possivel obter a superficie da janela: "
			<< SDL_GetError() << endl;
		exit(-2);
	}

	return screen;
}
