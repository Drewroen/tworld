/* sdlin.c: Reading the keyboard.
 *
 * Copyright (C) 2001-2010 by Brian Raiter and Madhav Shanbhag,
 * under the GNU General Public License. No warranty. See COPYING for details.
 */

#include	<SDL2/SDL.h>
#include	"sdlgen.h"
#include	"../defs.h"

/* Turn key-repeating on and off.
 * In SDL2, key repeat is handled by the OS and cannot be disabled programmatically.
 * We just return TRUE to indicate success.
 */
int setkeyboardrepeat(int enable)
{
    (void)enable;
    return TRUE;
}

/* Initialization.
 */
int _sdlinputinitialize(void)
{
    if (!_genericinputinitialize())
	return FALSE;

    /* In SDL2, text input is enabled to receive SDL_TEXTINPUT events */
    SDL_StartTextInput();
    return TRUE;
}
