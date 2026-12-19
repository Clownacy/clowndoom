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
        Here is a core component: drawing the floors and ceilings,
         while maintaining a per column clipping list only.
        Moreover, the sky areas have to be determined.

******************************************************************************/


#include <limits.h>
#include <stdlib.h>

#include "i_system.h"
#include "z_zone.h"
#include "w_wad.h"

#include "doomdef.h"
#include "doomstat.h"

#include "r_local.h"
#include "r_sky.h"


planefunction_t         floorfunc;
planefunction_t         ceilingfunc;

/* opening */

/* Here comes the obnoxious "visplane". */
#define MAXVISPLANES    1024 /* Previously 128, raised because No Rest for the Living MAP03 goes over the limit when rendering in HD. */
visplane_t              visplanes[MAXVISPLANES];
visplane_t*             lastvisplane;
visplane_t*             floorplane;
visplane_t*             ceilingplane;

/* ? */
#define MAXOPENINGS     (MAXIMUM_SCREENWIDTH*64)
int                     openings[MAXOPENINGS];
int*                    lastopening;


/* Clip values are the solid pixel bounding the range. */
/*  floorclip starts out SCREENHEIGHT */
/*  ceilingclip starts out -1 */
int                     floorclip[MAXIMUM_SCREENWIDTH];
int                     ceilingclip[MAXIMUM_SCREENWIDTH];

/* texture mapping */
colourindex_t**          planezlight;
fixed_t                 planeheight;

fixed_t                 yslope[MAXIMUM_SCREENHEIGHT];
fixed_t                 distscale[MAXIMUM_SCREENWIDTH];

fixed_t                 cachedheight[MAXIMUM_SCREENHEIGHT];
fixed_t                 cacheddistance[MAXIMUM_SCREENHEIGHT];
colourindex_t*          cachedlight[MAXIMUM_SCREENHEIGHT];
fixed_t                 columncos[MAXIMUM_SCREENWIDTH];
fixed_t                 columnsin[MAXIMUM_SCREENWIDTH];



/* R_InitPlanes */
/* Only at game startup. */
void R_InitPlanes (void)
{
  /* Doh! */
}


/* R_ClearPlanes */
/* At begining of frame. */
void R_ClearPlanes (void)
{
	int         i;

	/* opening / clipping determination */
	for (i=0 ; i<viewwidth ; i++)
	{
		floorclip[i] = viewheight;
		ceilingclip[i] = -1;
	}

	lastvisplane = visplanes;
	lastopening = openings;

	/* texture calculation */
	memset (cachedheight, 0, sizeof(cachedheight));
}




/* R_FindPlane */
visplane_t*
R_FindPlane
( fixed_t       height,
  int           picnum,
  int           lightlevel )
{
	visplane_t* check;
	size_t i;

	if (picnum == skyflatnum)
	{
		height = 0;                     /* all skys map together */
		lightlevel = 0;
	}

	for (check=visplanes; check<lastvisplane; check++)
	{
		if (height == check->height
			&& picnum == check->picnum
			&& lightlevel == check->lightlevel)
		{
			break;
		}
	}


	if (check < lastvisplane)
		return check;

	if (lastvisplane - visplanes == MAXVISPLANES)
		I_Error ("R_FindPlane: no more visplanes");

	lastvisplane++;

	check->height = height;
	check->picnum = picnum;
	check->lightlevel = lightlevel;
	check->minx = SCREENWIDTH;
	check->maxx = -1;
	check->miny = SCREENHEIGHT;
	check->maxy = -1;

	for (i = 0; i < CC_COUNT_OF(check->top); ++i)
		check->top[i] = INT_MAX;

	return check;
}


/* R_CheckPlane */
visplane_t*
R_CheckPlane
( visplane_t*   pl,
  int           start,
  int           stop )
{
	int         intrl;
	int         intrh;
	int         unionl;
	int         unionh;
	int         x;
	size_t      i;

	if (start < pl->minx)
	{
		intrl = pl->minx;
		unionl = start;
	}
	else
	{
		unionl = pl->minx;
		intrl = start;
	}

	if (stop > pl->maxx)
	{
		intrh = pl->maxx;
		unionh = stop;
	}
	else
	{
		unionh = pl->maxx;
		intrh = stop;
	}

	for (x=intrl ; x<= intrh ; x++)
		if (pl->top[x] != INT_MAX)
			break;

	if (x > intrh)
	{
		pl->minx = unionl;
		pl->maxx = unionh;

		/* use the same one */
		return pl;
	}

	/* make a new visplane */
	lastvisplane->height = pl->height;
	lastvisplane->picnum = pl->picnum;
	lastvisplane->lightlevel = pl->lightlevel;

	if (lastvisplane - visplanes == MAXVISPLANES)
		I_Error ("R_CheckPlane: no more visplanes");

	pl = lastvisplane++;
	pl->minx = start;
	pl->maxx = stop;
	pl->miny = SCREENHEIGHT;
	pl->maxy = -1;

	for (i = 0; i < CC_COUNT_OF(pl->top); ++i)
		pl->top[i] = INT_MAX;

	return pl;
}


/* R_DrawPlanes */
/* At the end of each frame. */
void R_DrawPlanes (void)
{
	visplane_t*         pl;
	int                 light;
	int                 x;
	int                 stop;
	int                 angle;

#ifdef RANGECHECK
	if (ds_p - drawsegs > MAXDRAWSEGS)
		I_Error ("R_DrawPlanes: drawsegs overflow (%li)",
				 (unsigned long)(ds_p - drawsegs));

	if (lastvisplane - visplanes > MAXVISPLANES)
		I_Error ("R_DrawPlanes: visplane overflow (%li)",
				 (unsigned long)(lastvisplane - visplanes));

	if (lastopening - openings > MAXOPENINGS)
		I_Error ("R_DrawPlanes: opening overflow (%li)",
				 (unsigned long)(lastopening - openings));
#endif

	for (x = 0; x < viewwidth; ++x)
	{
		angle_t angle = (viewangle + xtoviewangle[x])>>ANGLETOFINESHIFT;
		columncos[x] = FixedMul(finecosine[angle], distscale[x]);
		columnsin[x] = FixedMul(finesine[angle], distscale[x]);
	}

	for (pl = visplanes ; pl < lastvisplane ; pl++)
	{
		if (pl->minx > pl->maxx)
			continue;


		/* sky flat */
		if (pl->picnum == skyflatnum)
		{
			dc_iscale = pspriteiscale>>detailshift;

			/* Sky is allways drawn full bright, */
			/*  i.e. colormaps[0] is used. */
			/* BUGFIX: This now responds to non-lighting colour maps. */
			/* TODO: Make this toggleable? */
			dc_colormap = colormaps[players[displayplayer].fixedcolormap >= NUMLIGHTCOLORMAPS ? players[displayplayer].fixedcolormap : 0];
			dc_texturemid = skytexturemid;
			for (x=pl->minx ; x <= pl->maxx ; x++)
			{
				dc_yl = pl->top[x];
				dc_yh = pl->bottom[x];

				if (dc_yl <= dc_yh)
				{
					angle = (viewangle + xtoviewangle[x])>>ANGLETOSKYSHIFT;
					dc_x = x;
					dc_source = R_GetColumn(skytexture, angle);
					colfunc ();
				}
			}
			continue;
		}

		/* regular flat */
		ds_source = (unsigned char*)W_CacheLumpNum(firstflat +
								   flattranslation[pl->picnum],
								   PU_STATIC);

		planeheight = abs(pl->height-viewz);
		light = (pl->lightlevel >> LIGHTSEGSHIFT)+extralight;

		if (light >= LIGHTLEVELS)
			light = LIGHTLEVELS-1;

		if (light < 0)
			light = 0;

		planezlight = zlight[light];

		pl->top[pl->maxx+1] = INT_MAX;
		pl->top[pl->minx-1] = INT_MAX;

		stop = pl->maxx + 1;

		ds_x1 = pl->minx;
		ds_x2 = stop;
		ds_pl = pl;

	#ifdef RANGECHECK
		if (ds_x1<0
			|| ds_x2>viewwidth) /* TODO: Should this be scaledviewwidth? */
		{
			I_Error ("R_MapPlane: %i to %i",ds_x1,ds_x2);
		}
	#endif

		/* high or low detail */
		switch (viewheight / 128)
		{
			case 0:
			case 1:
				R_DrawSpan4 ();
				break;

			case 2:
			case 3:
				R_DrawSpan8 ();
				break;

			case 4:
			case 5:
			case 6:
			case 7:
				R_DrawSpan16 ();
				break;

			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				R_DrawSpan32 ();
				break;
		}

		Z_ChangeTag (ds_source, PU_CACHE);
	}
}
