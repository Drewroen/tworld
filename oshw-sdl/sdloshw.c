/* sdloshw.c: Top-level SDL2 management functions.
 *
 * Copyright (C) 2001-2010 by Brian Raiter and Madhav Shanbhag,
 * under the GNU General Public License. No warranty. See COPYING for details.
 */

#include	<stdio.h>
#include	<stdlib.h>
#include	<string.h>
#include	<SDL2/SDL.h>
#include	"sdlgen.h"
#include	"sdlsfx.h"
#include	"../err.h"

/* Values global to this library.
 */
oshwglobals	sdlg;

/* This is an automatically-generated file, which contains a
 * representation of the program's icon.
 */
#include	"ccicon.c"

/* Dispatch all events sitting in the SDL event queue.
 */
static void _eventupdate(int wait)
{
    static int	mouselastx = -1, mouselasty = -1;
    SDL_Event	event;

    if (wait)
	SDL_WaitEvent(NULL);

    while (SDL_PollEvent(&event)) {
	switch (event.type) {
	  case SDL_KEYDOWN:
	    if (windowmappos(mouselastx, mouselasty) < 0)
		SDL_ShowCursor(SDL_DISABLE);
	    /* Use scancode for consistent indexing - special keys have large keycodes in SDL2 */
	    keyeventcallback(event.key.keysym.scancode, TRUE);
	    break;
	  case SDL_KEYUP:
	    if (windowmappos(mouselastx, mouselasty) < 0)
		SDL_ShowCursor(SDL_DISABLE);
	    keyeventcallback(event.key.keysym.scancode, FALSE);
	    break;
	  case SDL_TEXTINPUT:
	    /* Handle text input for unicode characters */
	    if (event.text.text[0]) {
		int ch = (unsigned char)event.text.text[0];
		keyeventcallback(ch, TRUE);
		keyeventcallback(ch, FALSE);
	    }
	    break;
	  case SDL_MOUSEBUTTONDOWN:
	  case SDL_MOUSEBUTTONUP:
	    SDL_ShowCursor(SDL_ENABLE);
	    mouselastx = event.button.x;
	    mouselasty = event.button.y;
	    mouseeventcallback(event.button.x, event.button.y,
			       event.button.button,
			       event.type == SDL_MOUSEBUTTONDOWN);
	    break;
	  case SDL_MOUSEWHEEL:
	    SDL_ShowCursor(SDL_ENABLE);
	    /* Translate wheel events to button presses like SDL 1.2 did */
	    if (event.wheel.y > 0) {
		mouseeventcallback(mouselastx, mouselasty, TW_BUTTON_WHEELUP, TRUE);
		mouseeventcallback(mouselastx, mouselasty, TW_BUTTON_WHEELUP, FALSE);
	    } else if (event.wheel.y < 0) {
		mouseeventcallback(mouselastx, mouselasty, TW_BUTTON_WHEELDOWN, TRUE);
		mouseeventcallback(mouselastx, mouselasty, TW_BUTTON_WHEELDOWN, FALSE);
	    }
	    break;
	  case SDL_MOUSEMOTION:
	    SDL_ShowCursor(SDL_ENABLE);
	    mouselastx = event.motion.x;
	    mouselasty = event.motion.y;
	    break;
	  case SDL_QUIT:
	    exit(EXIT_SUCCESS);
	}
    }
}

/* Alter the window decoration.
 */
void setsubtitle(char const *subtitle)
{
    char	buf[270];

    if (!sdl_window)
	return;

    if (subtitle && *subtitle) {
	sprintf(buf, "Tile World - %.255s", subtitle);
	SDL_SetWindowTitle(sdl_window, buf);
    } else {
	SDL_SetWindowTitle(sdl_window, "Tile World");
    }
}

/* Read any additional data for the series.
 */
void readextensions(struct gameseries *series)
{
    /* Not implemented. */
}

/* Get number of seconds to skip at start of playback.
 */
int getreplaysecondstoskip(void)
{
    /* Not implemented. */
    return -1;
}

void copytoclipboard(char const *text)
{
    SDL_SetClipboardText(text);
}

/* Shut down SDL.
 */
static void shutdown(void)
{
    if (sdl_window) {
	SDL_DestroyWindow(sdl_window);
	sdl_window = NULL;
    }
    SDL_Quit();
}

/* Initialize SDL, create the program's icon, and then initialize
 * the other modules of the library.
 */
int oshwinitialize(int silence, int soundbufsize,
		   int showhistogram, int fullscreen)
{
    SDL_Surface	       *icon;

    geng.eventupdatefunc = _eventupdate;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
	errmsg(NULL, "Cannot initialize SDL system: %s\n", SDL_GetError());
	return FALSE;
    }
    atexit(shutdown);

    icon = SDL_CreateRGBSurfaceFrom(cciconimage, CXCCICON, CYCCICON,
				    32, 4 * CXCCICON,
				    0x0000FF, 0x00FF00, 0xFF0000, 0);
    if (icon) {
	/* Icon will be set when window is created in sdlout.c */
	SDL_FreeSurface(icon);
    } else
	warn("couldn't create icon surface: %s", SDL_GetError());

    return _generictimerinitialize(showhistogram)
	&& _sdltextinitialize()
	&& _generictileinitialize()
	&& _sdlinputinitialize()
	&& _sdloutputinitialize(fullscreen)
	&& _sdlsfxinitialize(silence, soundbufsize);
}

/* The real main().
 */
int main(int argc, char *argv[])
{
    return tworld(argc, argv);
}
