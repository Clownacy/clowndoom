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
     All the global variables that store the internal state.
     Theoretically speaking, the internal state of the engine
      should be found by looking at the variables collected
      here, and every relevant module will have to include
      this header file.
     In practice, things are a bit messy.

******************************************************************************/


#ifndef __D_STATE__
#define __D_STATE__

#include <stdio.h>

/* We need globally shared data structures, */
/*  for defining the global state variables. */
#include "doomdata.h"
#include "d_net.h"

/* We need the playr data structure as well. */
#include "d_player.h"


/* ------------------------ */
/* Command line parameters. */
extern  cc_bool nomonsters;     /* checkparm of -nomonsters */
extern  cc_bool respawnparm;    /* checkparm of -respawn */
extern  cc_bool fastparm;       /* checkparm of -fast */

extern  cc_bool devparm;        /* DEBUG: launched with -devparm */



/* ----------------------------------------------------- */
/* Game Mode - identify IWAD as shareware, retail etc. */
extern GameMode_t       gamemode;
extern GameMission_t    gamemission;

/* Set if homebrew PWAD stuff has been added. */
extern  cc_bool modifiedgame;


/* ------------------------------------------- */
/* Language. */
extern  Language_t   language;


/* ------------------------------------------- */
/* Selected skill type, map etc. */

/* Defaults for menu, methinks. */
extern  skill_t         startskill;
extern  int             startepisode;
extern  int             startmap;

extern  cc_bool         autostart;
extern  complevel_t     complevel;
extern  cc_bool         complevel_forced;

/* Selected by user. */
extern  skill_t         gameskill;
extern  unsigned int    gameepisode;
extern  unsigned int    gamemap;

/* Nightmare mode flag, single player. */
extern  cc_bool         respawnmonsters;

/* Netgame? Only true if >1 player. */
extern  cc_bool netgame;

/* Flag: true only if started as net deathmatch. */
/* An enum might handle altdeath/cooperative better. */
extern  deathmatch_t deathmatch;

/* ------------------------- */
/* Internal parameters for sound rendering. */
/* Current music/sfx card - index useless */
/*  w/o a reference LUT in a sound module. */
/* Ideally, this would use indices found */
/*  in: /usr/include/linux/soundcard.h */
/* extern int snd_MusicDevice; */
/* extern int snd_SfxDevice; */
/* Config file? Same disclaimer as above. */
/* extern int snd_DesiredMusicDevice; */
/* extern int snd_DesiredSfxDevice; */


/* ------------------------- */
/* Status flags for refresh. */

/* Depending on view size - no status bar? */
/* Note that there is no way to disable the */
/*  status bar explicitely. */
extern  cc_bool statusbaractive;

extern  cc_bool automapactive;  /* In AutoMap mode? */
extern  cc_bool menuactive;     /* Menu overlayed? */
extern  cc_bool paused;         /* Game Pause? */


extern  cc_bool         viewactive;

extern  cc_bool         nodrawers;
extern  cc_bool         noblit;

extern  int             viewwindowx;
extern  int             viewwindowy;
extern  int             viewheight;
extern  int             viewwidth;
extern  int             scaledviewwidth;






/* This one is related to the 3-screen display mode. */
/* ANG90 = left side, ANG270 = right */
extern  int     viewangleoffset;

/* Player taking events, and displaying. */
extern  int     consoleplayer;
extern  int     displayplayer;


/* ------------------------------------- */
/* Scores, rating. */
/* Statistics on a given map, for intermission. */
extern  int     totalkills;
extern  int     totalitems;
extern  int     totalsecret;

/* Timer, for scores. */
extern  int     levelstarttic;  /* gametic at level start */
extern  int     leveltime;      /* tics in game play for par */



/* -------------------------------------- */
/* DEMO playback/recording related stuff. */
/* No demo, there is a human player in charge? */
/* Disable save/end game? */
extern  cc_bool usergame;

/* ? */
extern  cc_bool demoplayback;
extern  cc_bool demorecording;

/* Quit after playing a demo from cmdline. */
extern  cc_bool         singledemo;




/* ? */
extern  gamestate_t     gamestate;






/* ----------------------------- */
/* Internal parameters, fixed. */
/* These are set by the engine, and not changed */
/*  according to user inputs. Partly load from */
/*  WAD, partly set at startup time. */



extern  int             gametic;


/* Bookkeeping on players - state. */
extern  player_t        players[MAXPLAYERS];

/* Alive? Disconnected? */
extern  cc_bool         playeringame[MAXPLAYERS];


/* Player spawn spots for deathmatch. */
#define MAX_DM_STARTS   10
extern  mapthing_t      deathmatchstarts[MAX_DM_STARTS];
extern  mapthing_t*     deathmatch_p;

/* Player spawn spots. */
extern  mapthing_t      playerstarts[MAXPLAYERS];

/* Intermission stats. */
/* Parameters for world map / intermission. */
extern  wbstartstruct_t         wminfo;


/* LUT of ammunition limits for each kind. */
/* This doubles with BackPack powerup item. */
extern  int             maxammo[NUMAMMO];





/* ----------------------------------------- */
/* Internal parameters, used for engine. */

/* File handling stuff. */
extern  char            basedefault[1024];
extern  FILE*           debugfile;

/* if true, load all graphics at level load */
extern  cc_bool         precache;


/* wipegamestate can be set to -1 */
/*  to force a wipe on the next draw */
extern  gamestate_t     wipegamestate;

/* ? */
/* debug flag to cancel adaptiveness */
extern  cc_bool         singletics;

extern  int             bodyqueslot;



/* Needed to store the number of the dummy sky flat. */
/* Used for rendering, */
/*  as well as tracking projectiles etc. */
extern int              skyflatnum;



/* Netgame stuff (buffers and pointers, i.e. indices). */

/* This is ??? */
extern  doomcom_t*      doomcom;

/* This points inside doomcom. */
extern  doomdata_t*     netbuffer;


extern  ticcmd_t        localcmds[BACKUPTICS];
extern  int             rndindex;

extern  int             maketic;
extern  int             nettics[MAXNETNODES];

extern  ticcmd_t        netcmds[MAXPLAYERS][BACKUPTICS];
extern  int             ticdup;



#endif
