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
        Rendering main loop and setup functions,
         utility functions (BSP, geometry, trigonometry).
        See tables.c, too.

******************************************************************************/


#include <stdlib.h>
#include <math.h>


#include "doomdef.h"
#include "d_net.h"

#include "m_bbox.h"

#include "am_map.h"
#include "m_misc.h"
#include "r_local.h"
#include "r_sky.h"
#include "st_stuff.h"
#include "i_system.h"
#include "i_video.h"
#include "v_video.h"




/* Fineangles in the SCREENWIDTH wide window. */
static unsigned int     field_of_view_angles;

int                     light_x_scale, light_y_scale;

int                     viewangleoffset;

/* increment every time a check is made */
int                     validcount = 1;


colourindex_t*          fixedcolormap;
extern colourindex_t**  walllights;

int                     centerx;
int                     centery;

fixed_t                 centerxfrac;
fixed_t                 centeryfrac;
fixed_t                 projection;

/* just for profiling purposes */
int                     framecount;

int                     sscount;
int                     linecount;
int                     loopcount;

fixed_t                 viewx;
fixed_t                 viewy;
fixed_t                 viewz;

angle_t                 viewangle;

fixed_t                 viewcos;
fixed_t                 viewsin;

player_t*               viewplayer;

/* 0 = high, 1 = low */
int                     detailshift;

/* precalculated math tables */
angle_t                 clipangle;

/* The viewangletox[viewangle + FINEANGLES/4] lookup */
/* maps the visible view angles to screen X coordinates, */
/* flattening the arc to a flat projection plane. */
/* There will be many angles mapped to the same X. */
int                     viewangletox[FINEANGLES/2];

/* The xtoviewangleangle[] table maps a screen pixel */
/* to the lowest viewangle that maps back to x ranges */
/* from clipangle to -clipangle. */
angle_t                 xtoviewangle[MAXIMUM_SCREENWIDTH+1];


/* UNUSED. */
/* The finetangentgent[angle+FINEANGLES/4] table */
/* holds the fixed_t tangent values for view angles, */
/* ranging from INT_MIN to 0 to INT_MAX. */
/* fixed_t              finetangent[FINEANGLES/2]; */

/* fixed_t              finesine[5*FINEANGLES/4]; */
const fixed_t*          finecosine = &finesine[FINEANGLES/4];


colourindex_t*          scalelight[LIGHTLEVELS][MAXLIGHTSCALE];
colourindex_t*          scalelightfixed[MAXLIGHTSCALE];
colourindex_t*          zlight[LIGHTLEVELS][MAXLIGHTZ];

/* bumped light from gun blasts */
int                     extralight;



DrawFunction colfunc;
DrawFunction basecolfunc;
DrawFunction reptcolfunc_pot;
DrawFunction reptcolfunc_npot;
DrawFunction fuzzcolfunc;
DrawFunction transcolfunc;
DrawFunction spanfunc;



/* R_AddPointToBox */
/* Expand a given bbox */
/* so that it encloses a given point. */
void
R_AddPointToBox
( int           x,
  int           y,
  fixed_t*      box )
{
	if (x< box[BOXLEFT])
		box[BOXLEFT] = x;
	if (x> box[BOXRIGHT])
		box[BOXRIGHT] = x;
	if (y< box[BOXBOTTOM])
		box[BOXBOTTOM] = y;
	if (y> box[BOXTOP])
		box[BOXTOP] = y;
}


/* R_PointOnSide */
/* Traverse BSP (sub) tree, */
/*  check point against partition plane. */
/* Returns side 0 (front) or 1 (back). */
int
R_PointOnSide
( fixed_t       x,
  fixed_t       y,
  node_t*       node )
{
	fixed_t     dx;
	fixed_t     dy;
	fixed_t     left;
	fixed_t     right;

	if (!node->dx)
	{
		if (x <= node->x)
			return node->dy > 0;

		return node->dy < 0;
	}
	if (!node->dy)
	{
		if (y <= node->y)
			return node->dx < 0;

		return node->dx > 0;
	}

	dx = (x - node->x);
	dy = (y - node->y);

	/* Try to quickly decide by looking at sign bits. */
	if ( (node->dy ^ node->dx ^ dx ^ dy)&0x80000000 )
	{
		if  ( (node->dy ^ dx) & 0x80000000 )
		{
			/* (left is negative) */
			return 1;
		}
		return 0;
	}

	left = FixedMul ( node->dy>>FRACBITS , dx );
	right = FixedMul ( dy , node->dx>>FRACBITS );

	if (right < left)
	{
		/* front side */
		return 0;
	}
	/* back side */
	return 1;
}


int
R_PointOnSegSide
( fixed_t       x,
  fixed_t       y,
  seg_t*        line )
{
	fixed_t     lx;
	fixed_t     ly;
	fixed_t     ldx;
	fixed_t     ldy;
	fixed_t     dx;
	fixed_t     dy;
	fixed_t     left;
	fixed_t     right;

	lx = line->v1->x;
	ly = line->v1->y;

	ldx = line->v2->x - lx;
	ldy = line->v2->y - ly;

	if (!ldx)
	{
		if (x <= lx)
			return ldy > 0;

		return ldy < 0;
	}
	if (!ldy)
	{
		if (y <= ly)
			return ldx < 0;

		return ldx > 0;
	}

	dx = (x - lx);
	dy = (y - ly);

	/* Try to quickly decide by looking at sign bits. */
	if ( (ldy ^ ldx ^ dx ^ dy)&0x80000000 )
	{
		if  ( (ldy ^ dx) & 0x80000000 )
		{
			/* (left is negative) */
			return 1;
		}
		return 0;
	}

	left = FixedMul ( ldy>>FRACBITS , dx );
	right = FixedMul ( dy , ldx>>FRACBITS );

	if (right < left)
	{
		/* front side */
		return 0;
	}
	/* back side */
	return 1;
}


/* R_PointToAngle */
/* To get a global angle from cartesian coordinates, */
/*  the coordinates are flipped until they are in */
/*  the first octant of the coordinate system, then */
/*  the y (<=x) is scaled and divided by x to get a */
/*  tangent (slope) value which is looked up in the */
/*  tantoangle[] table. */





angle_t
R_PointToAngle
( fixed_t       x,
  fixed_t       y )
{
	x -= viewx;
	y -= viewy;

	if ( (!x) && (!y) )
		return 0;

	if (x>= 0)
	{
		/* x >=0 */
		if (y>= 0)
		{
			/* y>= 0 */

			if (x>y)
			{
				/* octant 0 */
				return tantoangle[ SlopeDiv(y,x)];
			}
			else
			{
				/* octant 1 */
				return ANG90-1-tantoangle[ SlopeDiv(x,y)];
			}
		}
		else
		{
			/* y<0 */
			y = -y;

			if (x>y)
			{
				/* octant 8 */
				return -tantoangle[SlopeDiv(y,x)];
			}
			else
			{
				/* octant 7 */
				return ANG270+tantoangle[ SlopeDiv(x,y)];
			}
		}
	}
	else
	{
		/* x<0 */
		x = -x;

		if (y>= 0)
		{
			/* y>= 0 */
			if (x>y)
			{
				/* octant 3 */
				return ANG180-1-tantoangle[ SlopeDiv(y,x)];
			}
			else
			{
				/* octant 2 */
				return ANG90+ tantoangle[ SlopeDiv(x,y)];
			}
		}
		else
		{
			/* y<0 */
			y = -y;

			if (x>y)
			{
				/* octant 4 */
				return ANG180+tantoangle[ SlopeDiv(y,x)];
			}
			else
			{
				 /* octant 5 */
				return ANG270-1-tantoangle[ SlopeDiv(x,y)];
			}
		}
	}
	return 0;
}


angle_t
R_PointToAngle2
( fixed_t       x1,
  fixed_t       y1,
  fixed_t       x2,
  fixed_t       y2 )
{
	viewx = x1;
	viewy = y1;

	return R_PointToAngle (x2, y2);
}


fixed_t
R_PointToDist
( fixed_t       x,
  fixed_t       y )
{
	int         angle;
	fixed_t     dx;
	fixed_t     dy;
	fixed_t     temp;
	fixed_t     dist;

	dx = abs(x - viewx);
	dy = abs(y - viewy);

	if (dy>dx)
	{
		temp = dx;
		dx = dy;
		dy = temp;
	}

	angle = FixedDiv(dy,dx);
	angle = (tantoangle[ CC_MIN(FRACUNIT,angle)>>DBITS ]+ANG90) >> ANGLETOFINESHIFT;

	/* use as cosine */
	dist = FixedDiv (dx, finesine[angle] );

	return dist;
}




/* R_InitPointToAngle */
void R_InitPointToAngle (void)
{
	/* UNUSED - now getting from tables.c */
#if 0
	int i;
	long        t;
	float       f;
/* slope (tangent) to angle lookup */
	for (i=0 ; i<=SLOPERANGE ; i++)
	{
		f = atan( (float)i/SLOPERANGE )/(3.141592657*2);
		t = 0xffffffff*f;
		tantoangle[i] = t;
	}
#endif
}


/* R_InitTables */
void R_InitTables (void)
{
	/* UNUSED: now getting from tables.c */
#if 0
	int         i;
	float       a;
	float       fv;
	int         t;

	/* viewangle tangent table */
	for (i=0 ; i<FINEANGLES/2 ; i++)
	{
		a = (i-FINEANGLES/4+0.5)*PI*2/FINEANGLES;
		fv = FRACUNIT*tan (a);
		t = fv;
		finetangent[i] = t;
	}

	/* finesine table */
	for (i=0 ; i<5*FINEANGLES/4 ; i++)
	{
		/* OPTIMIZE: mirror... */
		a = (i+0.5)*PI*2/FINEANGLES;
		t = FRACUNIT*sin (a);
		finesine[i] = t;
	}
#endif

}



/* R_InitTextureMapping */
void R_InitTextureMapping (void)
{
	int                 i;
	int                 x;
	int                 t;
	fixed_t             focallength;

	/* Use tangent table to generate viewangletox: */
	/*  viewangletox will give the next greatest x */
	/*  after the view angle. */
	/* Calc focallength */
	/*  so field_of_view_angles angles covers SCREENWIDTH. */
	focallength = FixedDiv (centerxfrac,
							finetangent[FINEANGLES/4+field_of_view_angles/2] );

	for (i=0 ; i<FINEANGLES/2 ; i++)
	{
		if (finetangent[i] > FRACUNIT*2)
			t = -1;
		else if (finetangent[i] < -FRACUNIT*2)
			t = viewwidth+1;
		else
		{
			t = FixedMul (finetangent[i], focallength);
			t = (centerxfrac - t+FRACUNIT-1)>>FRACBITS;

			if (t < -1)
				t = -1;
			else if (t>viewwidth+1)
				t = viewwidth+1;
		}
		viewangletox[i] = t;
	}

	/* Scan viewangletox[] to generate xtoviewangle[]: */
	/*  xtoviewangle will give the smallest view angle */
	/*  that maps to x. */
	for (x=0;x<=viewwidth;x++)
	{
		i = 0;
		while (viewangletox[i]>x)
			i++;
		xtoviewangle[x] = (i<<ANGLETOFINESHIFT)-ANG90;
	}

	/* Take out the fencepost cases from viewangletox. */
	for (i=0 ; i<FINEANGLES/2 ; i++)
	{
		t = FixedMul (finetangent[i], focallength);
		t = centerx - t;

		if (viewangletox[i] == -1)
			viewangletox[i] = 0;
		else if (viewangletox[i] == viewwidth+1)
			viewangletox[i]  = viewwidth;
	}

	clipangle = xtoviewangle[0];
}



/* R_InitLightTables */
/* Only inits the zlight table, */
/*  because the scalelight table changes with view size. */
#define DISTMAP         (2*LIGHTINGRESOLUTIONSCALE)

void R_InitLightTables (void)
{
	int         i;
	int         j;
	int         level;
	int         startmap;
	int         scale;

	/* Calculate the light levels to use */
	/*  for each level / distance combination. */
	for (i=0 ; i< LIGHTLEVELS ; i++)
	{
		startmap = ((LIGHTLEVELS-1-i)*2)*NUMLIGHTCOLORMAPS/LIGHTLEVELS;
		for (j=0 ; j<MAXLIGHTZ ; j++)
		{
			scale = FixedDiv ((SCREENWIDTH/2*FRACUNIT)*NUMLIGHTCOLORMAPS_MUL, (j+1)*LIGHTZSHIFT);
			scale /= light_x_scale;
			level = startmap - scale/DISTMAP;

			if (level < 0)
				level = 0;

			if (level >= NUMLIGHTCOLORMAPS)
				level = NUMLIGHTCOLORMAPS-1;

			zlight[i][j] = colormaps[level];
		}
	}
}



/* R_SetViewSize */
/* Do not really change anything here, */
/*  because it might be in the middle of a refresh. */
/* The change will take effect next refresh. */
cc_bool         setsizeneeded;
int             setblocks;
int             setdetail;
int             setscreenwidth;
int             setscreenheight;
int             sethudscale;


void
R_SetViewSize
( int           blocks,
  int           detail,
  int           new_screen_width,
  int           new_screen_height,
  int           new_hud_scale )
{
	setsizeneeded = cc_true;
	setblocks = blocks;
	setdetail = detail;
	setscreenwidth = new_screen_width;
	setscreenheight = new_screen_height;
	sethudscale = new_hud_scale;
}


/* R_ExecuteSetViewSize */
void R_ExecuteSetViewSize (void)
{
	fixed_t     cosadj;
	fixed_t     dy;
	int         i;
	int         j;
	int         level;
	int         startmap;

	setsizeneeded = cc_false;

	/* TODO: These really should be moved somewhere else, somewhere higher-level. */
	SCREENWIDTH = setscreenwidth;
	SCREENHEIGHT = setscreenheight;
	HUD_SCALE = sethudscale;

	ST_setRefreshPending();
	AM_resolutionChanged();
	I_RenderSizeChanged();
	V_ClearScreen(SCREEN_STATUS_BAR);

	switch (setblocks)
	{
		case 11:
			scaledviewwidth = SCREENWIDTH;
			viewheight = SCREENHEIGHT;
			break;

		case 10:
			scaledviewwidth = SCREENWIDTH;
			viewheight = SCREENHEIGHT - ST_HEIGHT;
			break;

		default:
			scaledviewwidth = setblocks * SCREENWIDTH / 10;
			scaledviewwidth -= scaledviewwidth % BEVEL_SIZE;
			viewheight = setblocks * (SCREENHEIGHT - ST_HEIGHT) / 10;
			viewheight -= viewheight % BEVEL_SIZE;
			break;
	}

	detailshift = setdetail;
	viewwidth = scaledviewwidth>>detailshift;

	centery = viewheight/2;
	centerx = viewwidth/2;
	centerxfrac = centerx<<FRACBITS;
	centeryfrac = centery<<FRACBITS;
	projection = HORIZONTAL_FOV_CORRECTION(centerxfrac);

	if (!detailshift)
	{
		colfunc = basecolfunc = R_DrawColumn;
		reptcolfunc_pot = R_DrawRepeatingColumn_PowerOfTwo;
		reptcolfunc_npot = R_DrawRepeatingColumn_NonPowerOfTwo;
		fuzzcolfunc = R_DrawFuzzColumn;
		transcolfunc = R_DrawTranslatedColumn;
	}
	else
	{
		colfunc = basecolfunc = R_DrawColumnLow;
		reptcolfunc_pot = R_DrawRepeatingColumnLow_PowerOfTwo;
		reptcolfunc_npot = R_DrawRepeatingColumnLow_NonPowerOfTwo;
		fuzzcolfunc = R_DrawFuzzColumnLow;
		transcolfunc = R_DrawTranslatedColumnLow;
	}

	switch (viewheight / 256)
	{
		case 0:
			spanfunc = detailshift ? R_DrawSpanLow4 : R_DrawSpan4;
			break;

		case 1:
			spanfunc = detailshift ? R_DrawSpanLow8 : R_DrawSpan8;
			break;

		case 2:
		case 3:
			spanfunc = detailshift ? R_DrawSpanLow16 : R_DrawSpan16;
			break;

		default:
			spanfunc = detailshift ? R_DrawSpanLow32 : R_DrawSpan32;
			break;
	}

	R_InitBuffer (scaledviewwidth, viewheight);

	R_InitTextureMapping ();

	/* psprite scales */
	pspritescale = FRACUNIT*viewwidth/SCREENWIDTH*SCREENHEIGHT/ORIGINAL_SCREEN_HEIGHT;
	pspriteiscale = FRACUNIT*SCREENWIDTH/viewwidth*ORIGINAL_SCREEN_HEIGHT/SCREENHEIGHT;

	/* thing clipping */
	for (i=0 ; i<viewwidth ; i++)
		screenheightarray[i] = viewheight;

	/* planes */
	for (i=0 ; i<viewheight ; i++)
	{
		dy = ((i-viewheight/2)<<FRACBITS)+FRACUNIT/2;
		dy = abs(dy);
		yslope[i] = FixedDiv ( (viewwidth<<detailshift)/2*FRACUNIT, dy);
		yslope[i] = HORIZONTAL_FOV_CORRECTION(yslope[i]);
	}

	for (i=0 ; i<viewwidth ; i++)
	{
		cosadj = abs(finecosine[xtoviewangle[i]>>ANGLETOFINESHIFT]);
		distscale[i] = FixedDiv (FRACUNIT,cosadj);
	}

	/* Calculate the light levels to use */
	/*  for each level / scale combination. */
	for (i=0 ; i< LIGHTLEVELS ; i++)
	{
		startmap = ((LIGHTLEVELS-1-i)*2)*NUMLIGHTCOLORMAPS/LIGHTLEVELS;
		for (j=0 ; j<MAXLIGHTSCALE ; j++)
		{
			level = startmap - j*NUMLIGHTCOLORMAPS_MUL*SCREENWIDTH/(viewwidth<<detailshift)/DISTMAP;

			if (level < 0)
				level = 0;

			if (level >= NUMLIGHTCOLORMAPS)
				level = NUMLIGHTCOLORMAPS-1;

			scalelight[i][j] = colormaps[level];
		}
	}
}


static double FOV_RadiansToLinear(const double radians)
{
	return tan(radians / 2.0);
}

static double FOV_LinearToRadians(const double linear)
{
	return atan(linear) * 2.0;
}

static double FOV_DegreesToLinear(const unsigned int degrees)
{
	return FOV_RadiansToLinear(CC_DEGREE_TO_RADIAN(degrees));
}

static unsigned int FOV_LinearToDegrees(const double linear)
{
	return (unsigned int)CC_RADIAN_TO_DEGREE(FOV_LinearToRadians(linear));
}

static unsigned int FOV_Scale(const unsigned int fov, const double scale)
{
	return FOV_LinearToDegrees(FOV_DegreesToLinear(fov) * scale);
}

/* R_Init */
void R_Init (void)
{
	{
		/* Generate various values which are related to the field-of-view and aspect-ratio. */
		const double original_aspect_ratio = (double)ORIGINAL_SCREEN_WIDTH / ORIGINAL_SCREEN_HEIGHT;
		const double new_aspect_ratio = (double)SCREENWIDTH / SCREENHEIGHT;

		const unsigned int original_vertical_fov = 64; /* Absolutely disgusting! */
		const unsigned int original_horizontal_fov = FOV_Scale(original_vertical_fov, original_aspect_ratio);

		const unsigned int new_vertical_fov = field_of_view;
		const unsigned int new_horizontal_fov = FOV_Scale(new_vertical_fov, new_aspect_ratio);

		horizontal_fov_correction = FRACUNIT * FOV_DegreesToLinear(original_horizontal_fov) / FOV_DegreesToLinear(new_horizontal_fov);
		vertical_fov_correction = FRACUNIT * FOV_DegreesToLinear(original_vertical_fov) / FOV_DegreesToLinear(new_vertical_fov);

		field_of_view_angles = FINEANGLES * new_horizontal_fov / 360;
	}

	light_x_scale = FixedMul((1 << 12) / LIGHTINGRESOLUTIONSCALE, (SCREENWIDTH << FRACBITS) / ORIGINAL_SCREEN_WIDTH);
	light_y_scale = FixedMul((1 << 12) / LIGHTINGRESOLUTIONSCALE, (SCREENHEIGHT << FRACBITS) / ORIGINAL_SCREEN_HEIGHT);
	light_y_scale = VERTICAL_FOV_CORRECTION(light_y_scale);

	R_InitData ();
	I_Info ("\nR_InitData");
	R_InitPointToAngle ();
	I_Info ("\nR_InitPointToAngle");
	R_InitTables ();
	/* viewwidth / viewheight / detailLevel are set by the defaults */
	I_Info ("\nR_InitTables");

	R_SetViewSize (screenblocks, detailLevel, SCREENWIDTH, SCREENHEIGHT, HUD_SCALE);
	R_InitPlanes ();
	I_Info ("\nR_InitPlanes");
	R_InitLightTables ();
	I_Info ("\nR_InitLightTables");
	R_InitSkyMap ();
	I_Info ("\nR_InitSkyMap");
	R_InitTranslationTables ();
	I_Info ("\nR_InitTranslationsTables");

	framecount = 0;
}


/* R_PointInSubsector */
subsector_t*
R_PointInSubsector
( fixed_t       x,
  fixed_t       y )
{
	node_t*     node;
	int         side;
	int         nodenum;

	/* single subsector is a special case */
	if (!numnodes)
		return subsectors;

	nodenum = numnodes-1;

	while (! (nodenum & NF_SUBSECTOR) )
	{
		node = &nodes[nodenum];
		side = R_PointOnSide (x, y, node);
		nodenum = node->children[side];
	}

	return &subsectors[nodenum & ~NF_SUBSECTOR];
}



/* R_SetupFrame */
void R_SetupFrame (player_t* player)
{
	int         i;

	viewplayer = player;
	viewx = player->mo->x;
	viewy = player->mo->y;
	viewangle = player->mo->angle + viewangleoffset;
	extralight = player->extralight;

	viewz = player->viewz;

	viewsin = finesine[viewangle>>ANGLETOFINESHIFT];
	viewcos = finecosine[viewangle>>ANGLETOFINESHIFT];

	sscount = 0;

	if (player->fixedcolormap)
	{
		fixedcolormap =
			colormaps[player->fixedcolormap];

		walllights = scalelightfixed;

		for (i=0 ; i<MAXLIGHTSCALE ; i++)
			scalelightfixed[i] = fixedcolormap;
	}
	else
		fixedcolormap = 0;

	framecount++;
	validcount++;
}



/* R_RenderView */
void R_RenderPlayerView (player_t* player)
{
	R_SetupFrame (player);

	/* Clear buffers. */
	R_ClearClipSegs ();
	R_ClearDrawSegs ();
	R_ClearPlanes ();
	R_ClearSprites ();

	/* check for new console commands. */
	NetUpdate ();

	/* The head node is the last node output. */
	R_RenderBSPNode (numnodes-1);

	/* Check for new console commands. */
	NetUpdate ();

	R_DrawPlanes ();

	/* Check for new console commands. */
	NetUpdate ();

	R_DrawMasked ();

	/* Check for new console commands. */
	NetUpdate ();
}
