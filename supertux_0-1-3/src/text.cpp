//  $Id: text.cpp 1016 2004-05-07 00:20:29Z rmcruz $
//
//  SuperTux
//  Copyright (C) 2004 Tobias Glaesser <tobi.web@gmx.de>
//
//  This program is free software; you can redistribute it and/or
//  modify it under the terms of the GNU General Public License
//  as published by the Free Software Foundation; either version 2
//  of the License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program; if not, write to the Free Software
//  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA
//  02111-1307, USA.

#include <stdlib.h>
#include <string.h>
#include "globals.h"
#include "defines.h"
#include "screen.h"
#include "text.h"
#include "screenshot.h"

const char textyfixdata[] = {
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // $00AX
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // $00BX
	1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, // $00CX
	0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0, // $00DX
	1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, // $00EX
	0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 1, // $00FX
};
const char *mediumtextyfix = nullptr;

Text::Text(const std::string& file, int kind_, int w_, int h_)
{
  kind = kind_;
  w = w_;
  h = h_;

  int mx, my;
  SDL_Surface *conv;
  int pixels;
  int i;

  if(kind == TEXT_TEXT)
    {
      mx = 26;
      my = 3;
    }
  else if(kind == TEXT_NUM)
    {
      mx = 10;
      my = 1;
    }
  else
    {
      mx = 0;
      my = 0;
    }

  chars = new Surface(file, USE_ALPHA);

  // Load shadow font.
  conv = SDL_DisplayFormatAlpha(chars->impl->get_SDL_surface());
  pixels = conv->w * conv->h;
  SDL_LockSurface(conv);
  for(i = 0; i < pixels; ++i)
    {
      Uint32 *p = (Uint32 *)conv->pixels + i;
      *p = *p & conv->format->Amask;
    }
  SDL_UnlockSurface(conv);
  SDL_SetAlpha(conv, SDL_SRCALPHA, 128);
  shadow_chars = new Surface(conv, USE_ALPHA);

  SDL_FreeSurface(conv);
}

Text::~Text()
{
  delete chars;
  delete shadow_chars;
}

void
Text::draw(const  char* text, int x, int y, int shadowsize, int update)
{
  if(text != NULL)
    {
      if(shadowsize != 0)
        draw_chars(shadow_chars, text,x+shadowsize,y+shadowsize, update);

      draw_chars(chars, text,x,y, update);
    }
}

void
Text::draw_chars(Surface* pchars,const char* text, int x, int y, int update)
{
	const char *curenttextyfix = nullptr;
	int i,j,len,extra,toadd;
	wchar_t tmp_char;
	wchar_t *tmp_array;

	tmp_array = convertutf8text(text);
	len = wcslen(tmp_array);
	int w = this->w;
	int h = this->h;

	if(kind == TEXT_TEXT)
	{
		if(w<=8)
		{
			toadd = 1;
			curenttextyfix = textyfixdata;
		}
		else
		{
			toadd = 2;
			curenttextyfix = mediumtextyfix;
		}

		for( i = 0, j = 0; i < len; ++i,++j)
		{
			tmp_char = tmp_array[i];
			extra = 0;

			if(tmp_char == 0x20) { }
			else if(tmp_char == '\r') { --j; }
			else if(tmp_char >= 0x21 && tmp_char <= 0x7F)
			{
				tmp_char -= 0x20;
				pchars->draw_part((int)(tmp_char%16)*w, h*(tmp_char/16),
					x+(j*w), y, w, h, 255, update);
			}
			else if(tmp_char >= 0xA0 && tmp_char <= 0xFF) // 0x17F
			{
				tmp_char -= 0xA0;
				if(curenttextyfix)
					if(curenttextyfix[tmp_char])
						extra = toadd;

				pchars->draw_part((int)(tmp_char%16)*w, h*(tmp_char/16+6),
					x+(j*w), y-extra, w, h, 255, update);
			}
			else if (tmp_char == '\n')
			{
				y += h + 2;
				j = 0;
			}
			else
			{
				pchars->draw_part(0, 0, x+(j*w), y, w, h, 255, update);
			}
		}
	}
	else if(kind == TEXT_NUM)
	{
		tmp_char = tmp_array[i];
		for( i = 0, j = 0; i < len; ++i, ++j)
		{
			if(tmp_char >= '0' && tmp_char <= '9')
			{
				pchars->draw_part((int)(tmp_char - '0')*w, 0,
					x+(j*w), y, w, h, 255, update);
			}
			else if(tmp_char == '\n')
			{
			    y += h + 2;
			    j = 0;
			}
		}
	}

	delete[] tmp_array;
	tmp_array = nullptr;
}

void
Text::draw_align(const char* text, int x, int y,
                      TextHAlign halign, TextVAlign valign, int shadowsize, int update)
{
  if(text != NULL)
    {
      switch (halign)
        {
        case A_RIGHT:
          x += -(getutf8len(text)*w);
          break;
        case A_HMIDDLE:
          x += -((getutf8len(text)*w)/2);
          break;
        case A_LEFT:
          // default
          break;
        }

      switch (valign)
        {
        case A_BOTTOM:
          y -= h;
          break;

        case A_VMIDDLE:
          y -= h/2;

        case A_TOP:
          // default
          break;
        }

      draw(text, x, y, shadowsize, update);
    }
}

void
Text::drawf(const  char* text, int x, int y,
                 TextHAlign halign, TextVAlign valign, int shadowsize, int update)
{
  if(text != NULL)
    {
      if(halign == A_RIGHT)  /* FIXME: this doesn't work correctly for strings with newlines.*/
        x += screen->w - (getutf8len(text)*w);
      else if(halign == A_HMIDDLE)
        x += screen->w/2 - ((getutf8len(text)*w)/2);

      if(valign == A_BOTTOM)
        y += screen->h - h;
      else if(valign == A_VMIDDLE)
        y += screen->h/2 - h/2;

      draw(text,x,y,shadowsize, update);
    }
}

/* --- ERASE TEXT: --- */

void
Text::erasetext(const  char * text, int x, int y, Surface * ptexture, int update, int shadowsize)
{
  SDL_Rect dest;

  dest.x = x;
  dest.y = y;
  dest.w = getutf8len(text) * w + shadowsize;
  dest.h = h;

  if (dest.w > screen->w)
    dest.w = screen->w;

  ptexture->draw_part(dest.x,dest.y,dest.x,dest.y,dest.w,dest.h, 255, update);

  if (update == UPDATE)
    update_rect(screen, dest.x, dest.y, dest.w, dest.h);
}


/* --- ERASE CENTERED TEXT: --- */

void
Text::erasecenteredtext(const  char * text, int y, Surface * ptexture, int update, int shadowsize)
{
  erasetext(text, screen->w / 2 - (getutf8len(text) * 8), y, ptexture, update, shadowsize);
}


/* --- SCROLL TEXT FUNCTION --- */

#define MAX_VEL     10
#define SPEED_INC   0.01
#define SCROLL      60
#define ITEMS_SPACE 4

void display_text_file(const std::string& file, const std::string& surface, float scroll_speed)
{
  Surface* sur = new Surface(datadir + surface, IGNORE_ALPHA);
  display_text_file(file, sur, scroll_speed);
  delete sur;
}

void display_text_file(const std::string& file, Surface* surface, float scroll_speed)
{
  int done;
  float scroll;
  float speed;
  int y;
  int length;
  FILE* fi;
  char temp[1024];
  string_list_type names;
  char filename[1024];
  string_list_init(&names);
  std::string filewithoutext;

  if(file.length() >= 4 && file.compare(file.length() - 4, 4, ".txt") == 0)
  {
    filewithoutext = file.substr(0, file.length() - 4);
    sprintf(filename,"%s/texts/%s-%s.txt", datadir.c_str(), filewithoutext.c_str(),
      getgametext(TXTID_FILELOCALEID));
  }
  else
  {
    sprintf(filename,"%s/texts/%s-%s", datadir.c_str(), file.c_str(), getgametext(TXTID_FILELOCALEID));
  }

  if((fi = fopen(filename,"r")) == NULL)
    sprintf(filename,"%s/texts/%s", datadir.c_str(), file.c_str());

  if((fi = fopen(filename,"r")) != NULL)
    {
      while(fgets(temp, sizeof(temp), fi) != NULL)
        {
          temp[strlen(temp)-1]='\0';
          string_list_add_item(&names,temp);
        }
      fclose(fi);
    }
  else
    {
      string_list_add_item(&names,"File was not found!");
      string_list_add_item(&names,filename);
      string_list_add_item(&names,"Shame on the guy, who");
      string_list_add_item(&names,"forgot to include it");
      string_list_add_item(&names,"in your SuperTux distribution.");
    }


  scroll = 0;
  speed = scroll_speed / 50;
  done = 0;

  length = names.num_items;

  SDL_EnableKeyRepeat(SDL_DEFAULT_REPEAT_DELAY, SDL_DEFAULT_REPEAT_INTERVAL);

  Uint32 lastticks = SDL_GetTicks();
  while(done == 0)
    {
      /* in case of input, exit */
      SDL_Event event;
      while(SDL_PollEvent(&event))
        switch(event.type)
          {
          case SDL_KEYDOWN:
            switch(event.key.keysym.sym)
              {
              case SDLK_UP:
                speed -= SPEED_INC;
                break;
              case SDLK_DOWN:
                speed += SPEED_INC;
                break;
              case SDLK_SPACE:
              case SDLK_RETURN:
                if(speed >= 0)
                  scroll += SCROLL;
                break;
              case SDLK_ESCAPE:
                done = 1;
                break;
#ifndef NOSCREENSHOT
              case SDLK_F12:
                takescreenshot();
                break;
#endif
              default:
                break;
              }
            break;
          case SDL_QUIT:
            done = 1;
            break;
	  // Joystick.
          case  SDL_JOYHATMOTION:
            if(event.jhat.value == SDL_HAT_UP)
              speed -= SPEED_INC;
            if(event.jhat.value == SDL_HAT_DOWN)
              speed += SPEED_INC;
            break;
          case  SDL_JOYAXISMOTION:
            if(event.jaxis.axis == joystick_keymap.y_axis)
            {
              if (event.jaxis.value > 1024)
                speed += SPEED_INC;
              else if (event.jaxis.value < -1024)
                speed -= SPEED_INC;
            }
            break;
          // Default.
          default:
            break;
          }

      if(speed > MAX_VEL)
        speed = MAX_VEL;
      else if(speed < -MAX_VEL)
        speed = -MAX_VEL;

      /* draw the credits */
      surface->draw_bg();

      y = 0;
      for(int i = 0; i < length; i++)
        {
        switch(names.item[i][0])
          {
          case ' ':
            white_small_text->drawf(names.item[i]+1, 0, screen->h+y-int(scroll),
                A_HMIDDLE, A_TOP, 1);
            y += white_small_text->h+ITEMS_SPACE;
            break;
          case '	':
            white_text->drawf(names.item[i]+1, 0, screen->h+y-int(scroll),
                A_HMIDDLE, A_TOP, 1);
            y += white_text->h+ITEMS_SPACE;
            break;
          case '-':
            white_big_text->drawf(names.item[i]+1, 0, screen->h+y-int(scroll),
                A_HMIDDLE, A_TOP, 3);
            y += white_big_text->h+ITEMS_SPACE;
            break;
          default:
            blue_text->drawf(names.item[i], 0, screen->h+y-int(scroll),
                A_HMIDDLE, A_TOP, 1);
            y += blue_text->h+ITEMS_SPACE;
            break;
          }
        }

      flipscreen();

      if(screen->h+y-scroll < 0 && 20+screen->h+y-scroll < 0)
        done = 1;

      Uint32 ticks = SDL_GetTicks();
      scroll += speed * (ticks - lastticks);
      lastticks = ticks;
      if(scroll < 0)
        scroll = 0;

      SDL_Delay(10);
    }
  string_list_free(&names);

  SDL_EnableKeyRepeat(0, 0);    // disables key repeating
  Menu::set_current(main_menu);
}

