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
        System specific interface stuff.

******************************************************************************/


#ifndef __R_DRAW__
#define __R_DRAW__

#include "doomdef.h"

#define BEVEL_SIZE (8*HUD_SCALE)


extern colourindex_t*   dc_colormap;
extern int              dc_x;
extern int              dc_yl;
extern int              dc_yh;
extern fixed_t          dc_iscale;
extern fixed_t          dc_texturemid;

/* first pixel in a column */
extern unsigned char*            dc_source;


/* The span blitting interface. */
/* Hook in assembler or system specific BLT */
/*  here. */
void    R_DrawRepeatingColumn_PowerOfTwo (void);
void    R_DrawRepeatingColumn_NonPowerOfTwo (void);

void    R_DrawRepeatingColumnLow_PowerOfTwo (void);
void    R_DrawRepeatingColumnLow_NonPowerOfTwo (void);

void    R_DrawColumn (void);
void    R_DrawColumnLow (void);

/* The Spectre/Invisibility effect. */
void    R_DrawFuzzColumn (void);
void    R_DrawFuzzColumnLow (void);

/* Draw with color translation tables, */
/*  for player sprite rendering, */
/*  Green/Red/Blue/Indigo shirts. */
void    R_DrawTranslatedColumn (void);
void    R_DrawTranslatedColumnLow (void);

void
R_VideoErase
( int           x,
  int           y,
  int           w,
  int           h );

extern int              ds_x1;
extern int              ds_x2;
extern visplane_t*      ds_pl;

/* start of a 64*64 tile image */
extern unsigned char*            ds_source;

extern basiccolourmap_t         translationtables[3];
extern unsigned char            *dc_translation;


/* Span blitting for rows, floor/ceiling. */
/* No Sepctre effect needed. */
void    R_DrawSpan4 (void);
void    R_DrawSpan8 (void);
void    R_DrawSpan16 (void);
void    R_DrawSpan32 (void);

/* Low resolution mode, 160x200? */
void    R_DrawSpanLow4 (void);
void    R_DrawSpanLow8 (void);
void    R_DrawSpanLow16 (void);
void    R_DrawSpanLow32 (void);


void
R_InitBuffer
( int           width,
  int           height );


/* Initialize color translation tables, */
/*  for player rendering etc. */
void    R_InitTranslationTables (void);



/* Rendering function. */
void R_FillBackScreen (void);

/* If the view size is not full screen, draws a border around it. */
void R_DrawViewBorder (void);



#endif
