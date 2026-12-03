/**************************************************/
/* Game: SuperTux (0.1.3)                         */
/* Additional Programing: Fernando D. S.          */
/* https://linktr.ee/suikazeraider                */
/**************************************************/
#include "screenshot.h"
#ifndef NOSCREENSHOT

// Includes.
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include "globals.h"

/**************************************************/
/* Take Screenshot.                               */
/**************************************************/
bool takescreenshot(void)
{
	// Variables.
	SDL_Surface* screenshot;
	char filename[1024];
	time_t now = time(NULL);
	struct tm* t = localtime(&now);
	int w = screen->w;
	int h = screen->h;
	Uint8 *temp_row, *pixels;

	// Get Filename.
	snprintf(filename, sizeof(filename),
		"%s/supertux-%04d-%02d-%02d-%02d-%02d-%02d.bmp",
		st_screenshot_dir,
		t->tm_year + 1900,
		t->tm_mon + 1,
		t->tm_mday,
		t->tm_hour,
		t->tm_min,
		t->tm_sec);

	// Get Image.
#ifndef NOOPENGL
	// Image From OpenGL Rendering.
	if(use_gl)
	{
		// Create Temporal Surface.
		w = screen->w;
		h = screen->h;
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
		screenshot = SDL_CreateRGBSurface(SDL_SWSURFACE, w, h, 24, 0xFF0000, 0x00FF00, 0x0000FF, 0);
#else
		screenshot = SDL_CreateRGBSurface(SDL_SWSURFACE, w, h, 24, 0x0000FF, 0x00FF00, 0xFF0000, 0);
#endif
		if(!screenshot)
			return false;

		// Fill The Surface.
		glReadBuffer(GL_BACK);
		glPixelStorei(GL_PACK_ALIGNMENT, 1);
		glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, screenshot->pixels);
		if(!screenshot)
			return false;

		// Invert Surface - Vertical.
		temp_row = (Uint8*)malloc(w * 3);
		if (temp_row)
		{
			pixels = (Uint8*)screenshot->pixels;
			for (int y = 0; y < h / 2; y++)
			{
				Uint8* row1 = pixels + y * screenshot->pitch;
				Uint8* row2 = pixels + (h - 1 - y) * screenshot->pitch;
				memcpy(temp_row, row1, w * 3);
				memcpy(row1, row2, w * 3);
				memcpy(row2, temp_row, w * 3);
			}
			free(temp_row);
		}
	}
	else
	{
#endif
		// Image From SDL Rendering.
		screenshot = screen;
		if(!screenshot)
			return false;
#ifndef NOOPENGL
	}
#endif

	// Save Surface.
	if(SDL_SaveBMP(screenshot, filename) != 0)
	{
		if(use_gl && screenshot)
			SDL_FreeSurface(screenshot);
		return false;
	}

	// Return.
	if(use_gl && screenshot)
		SDL_FreeSurface(screenshot);
	return true;
}
#endif
