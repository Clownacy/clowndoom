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
    Internally used data structures for virtually everything,
     key definitions, lots of other stuff.

******************************************************************************/

#ifndef __DOOMDEF__
#define __DOOMDEF__

#include <string.h>

#include "m_fixed.h"

/* Global parameters/defines. */
/* DOOM version */
enum { VERSION =  110 };


/* Game mode handling - identify IWAD version */
/*  to handle IWAD dependend animations etc. */
typedef enum
{
  shareware,    /* DOOM 1 shareware, E1, M9 */
  registered,   /* DOOM 1 registered, E3, M27 */
  commercial,   /* DOOM 2 retail, E1 M34 */
  /* DOOM 2 german edition not handled */
  retail,       /* DOOM 1 retail, E4, M36 */
  indetermined  /* Well, no IWAD found. */

} GameMode_t;


/* Mission packs - might be useful for TC stuff? */
typedef enum
{
  doom,         /* DOOM 1 */
  doom2,        /* DOOM 2 */
  pack_tnt,     /* TNT mission pack */
  pack_plut,    /* Plutonia pack */
  pack_master,  /* Master Levels */
  pack_nerve,   /* No Rest for the Living */
  none

} GameMission_t;


/* Identify language to use, software localization. */
typedef enum
{
  english,
  french,
  german,
  unknown

} Language_t;


/* If rangecheck is undefined, */
/* most parameter validation debugging code will not be compiled */
#ifndef NDEBUG
#define RANGECHECK
#endif

/* This one switches between MIT SHM (no proper mouse) */
/* and XFree86 DGA (mickey sampling). The original */
/* linuxdoom used SHM, which is default. */
/* #define X11_DGA              1 */


/* Do not change these two! */
#define ORIGINAL_SCREEN_WIDTH  320
#define ORIGINAL_SCREEN_HEIGHT 200

extern int SCREENWIDTH, SCREENHEIGHT;
extern int automatic_resolution;

#ifdef LOW_END
#define MAXIMUM_RESOLUTION_SCALE 1
#define MAXIMUM_SCREENHEIGHT ORIGINAL_SCREEN_HEIGHT
#define MAXIMUM_SCREENWIDTH  ORIGINAL_SCREEN_WIDTH
#else
/* Support an absolute maximum of 21:9 at 4K. */
#define MAXIMUM_RESOLUTION_SCALE 9 /* Roughly 4K as a maximum */
#define MAXIMUM_SCREENHEIGHT (ORIGINAL_SCREEN_HEIGHT * MAXIMUM_RESOLUTION_SCALE)
#define MAXIMUM_SCREENWIDTH  (MAXIMUM_SCREENHEIGHT * 21 / 9)
#endif

extern int HUD_SCALE;

#define X_CENTRE(x) ((SCREENWIDTH / 2) - ((ORIGINAL_SCREEN_WIDTH / 2 - (x)) * HUD_SCALE))
#define X_LEFT(x) (x)
#define X_RIGHT(x) (SCREENWIDTH - ((ORIGINAL_SCREEN_WIDTH - (x)) * HUD_SCALE))

#define Y_CENTRE(x) ((SCREENHEIGHT / 2) - ((ORIGINAL_SCREEN_HEIGHT / 2 - (x)) * HUD_SCALE))
#define Y_TOP(x) (x)
#define Y_BOTTOM(x) (SCREENHEIGHT - ((ORIGINAL_SCREEN_HEIGHT - (x)) * HUD_SCALE))

extern int field_of_view;
extern fixed_t horizontal_fov_correction, vertical_fov_correction;

#define HORIZONTAL_FOV_CORRECTION(x) FixedMul(x, horizontal_fov_correction)
#define VERTICAL_FOV_CORRECTION(x) FixedMul(x, vertical_fov_correction)




/* The maximum number of players, multiplayer/networking. */
#define MAXPLAYERS              4

/* State updates, number of tics / second. */
#define TICRATE         35

/* The current state of the game: whether we are */
/* playing, gazing at the intermission screen, */
/* the game final animation, or a demo. */
typedef enum
{
	GS_FORCEWIPE = -1,
	GS_LEVEL,
	GS_INTERMISSION,
	GS_FINALE,
	GS_DEMOSCREEN
} gamestate_t;

/* Difficulty/skill settings/filters. */

/* Skill flags. */
#define MTF_EASY                (1<<0)
#define MTF_NORMAL              (1<<1)
#define MTF_HARD                (1<<2)

/* Deaf monsters/do not react to sound. */
#define MTF_AMBUSH              (1<<3)

typedef enum
{
	sk_baby,
	sk_easy,
	sk_medium,
	sk_hard,
	sk_nightmare
} skill_t;




/* Key cards. */
typedef enum
{
	it_bluecard,
	it_yellowcard,
	it_redcard,
	it_blueskull,
	it_yellowskull,
	it_redskull,

	NUMCARDS

} card_t;



/* The defined weapons, */
/*  including a marker indicating */
/*  user has not changed weapon. */
typedef enum
{
	wp_fist,
	wp_pistol,
	wp_shotgun,
	wp_chaingun,
	wp_missile,
	wp_plasma,
	wp_bfg,
	wp_chainsaw,
	wp_supershotgun,

	NUMWEAPONS,

	/* No pending weapon change. */
	wp_nochange,

	wp_previous,
	wp_next

} weapontype_t;


/* Ammunition types defined. */
typedef enum
{
	am_clip,    /* Pistol / chaingun ammo. */
	am_shell,   /* Shotgun / double barreled shotgun. */
	am_cell,    /* Plasma rifle, BFG. */
	am_misl,    /* Missile launcher. */
	NUMAMMO,
	am_noammo   /* Unlimited for chainsaw / fist. */

} ammotype_t;


/* Power up artifacts. */
typedef enum
{
	pw_invulnerability,
	pw_strength,
	pw_invisibility,
	pw_ironfeet,
	pw_allmap,
	pw_infrared,
	NUMPOWERS

} powertype_t;



/* Power up durations, */
/*  how many seconds till expiration, */
/*  assuming TICRATE is 35 ticks/second. */
typedef enum
{
	INVULNTICS  = (30*TICRATE),
	INVISTICS   = (60*TICRATE),
	INFRATICS   = (120*TICRATE),
	IRONTICS    = (60*TICRATE)

} powerduration_t;



typedef enum
{
	DM_OFF,
	DM_STANDARD,
	DM_ALTERNATE
} deathmatch_t;



typedef enum
{
	COMPLEVEL_DOOM_1_2,
	COMPLEVEL_DOOM_1_666,
	COMPLEVEL_DOOM_1_9,
	COMPLEVEL_ULTIMATE_DOOM,
	COMPLEVEL_FINAL_DOOM,
	COMPLEVEL_CUSTOM = (unsigned int)-1
} complevel_t;




/* DOOM keyboard definition. */
/* This is the stuff configured by Setup.Exe. */
/* Most key data are simple ascii (uppercased). */
#define KEY_RIGHTARROW  0xae
#define KEY_LEFTARROW   0xac
#define KEY_UPARROW     0xad
#define KEY_DOWNARROW   0xaf
#define KEY_ESCAPE      27
#define KEY_ENTER       13
#define KEY_TAB         9
#define KEY_F1          (0x80+0x3b)
#define KEY_F2          (0x80+0x3c)
#define KEY_F3          (0x80+0x3d)
#define KEY_F4          (0x80+0x3e)
#define KEY_F5          (0x80+0x3f)
#define KEY_F6          (0x80+0x40)
#define KEY_F7          (0x80+0x41)
#define KEY_F8          (0x80+0x42)
#define KEY_F9          (0x80+0x43)
#define KEY_F10         (0x80+0x44)
#define KEY_F11         (0x80+0x57)
#define KEY_F12         (0x80+0x58)

#define KEY_BACKSPACE   127
#define KEY_PAUSE       0xff

#define KEY_EQUALS      0x3d
#define KEY_MINUS       0x2d

#define KEY_RSHIFT      (0x80+0x36)
#define KEY_RCTRL       (0x80+0x1d)
#define KEY_RALT        (0x80+0x38)

#define KEY_LALT        KEY_RALT



/* DOOM basic types (boolean), */
/*  and max/min values. */
/* #include "doomtype.h" */

/* Fixed point. */
/* #include "m_fixed.h" */

/* Endianess handling. */
/* #include "m_swap.h" */


/* Binary Angles, sine/cosine/atan lookups. */
/* #include "tables.h" */

/* Event type. */
/* #include "d_event.h" */

/* Game function, skills. */
/* #include "g_game.h" */

/* All external data is defined here. */
/* #include "doomdata.h" */

/* All important printed strings. */
/* Language selection (message strings). */
/* #include "dstrings.h" */

/* Player is a special actor. */
/* struct player_s; */


/* #include "d_items.h" */
/* #include "d_player.h" */
/* #include "p_mobj.h" */
/* #include "d_net.h" */

/* PLAY */
/* #include "p_tick.h" */




/* Header, generated by sound utility. */
/* The utility was written by Dave Taylor. */
/* #include "sounds.h" */

/* TODO: There is surely a more portable thing that we could use here? */
#define D_ALIGNMENT CC_MAX(sizeof(size_t), sizeof(void*))



#endif          /* __DOOMDEF__ */
