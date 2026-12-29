/******************************************************************************

   Copyright (C) 1993-1996 by id Software, Inc.

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License
   as published by the Free Software Foundation; either version 3
   of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   DESCRIPTION:
        Mission start screen wipe/melt, special effects.

******************************************************************************/


#ifndef __F_WIPE_H__
#define __F_WIPE_H__

#include "doomdef.h"

/*                       SCREEN WIPE PACKAGE */

enum
{
	/* simple gradual pixel change for 8-bit only */
	wipe_ColorXForm,

	/* weird screen melt */
	wipe_Melt,

	wipe_NUMWIPES
};

void wipe_StartScreen(void);
void wipe_EndScreen(void);
cc_bool wipe_ScreenWipe(int wipeno, int ticks);

#endif
