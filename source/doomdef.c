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
    DoomDef - basic defines for DOOM, e.g. Version, game mode
     and skill level, and display parameters.

******************************************************************************/


#include "doomdef.h"

/* Location for any defines turned variables. */

int SCREENWIDTH = ORIGINAL_SCREEN_WIDTH, SCREENHEIGHT = ORIGINAL_SCREEN_HEIGHT;
int automatic_resolution = 0;

/* Try to keep this to powers of two to prevent rounding errors. */
int HUD_SCALE = 1;

int field_of_view = 64;
fixed_t horizontal_fov_correction = FRACUNIT, vertical_fov_correction = FRACUNIT;
