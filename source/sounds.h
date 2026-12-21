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
        Created by the sound utility written by Dave Taylor.
        Kept as a sample, DOOM2  sounds. Frozen.

******************************************************************************/

#ifndef __SOUNDS__
#define __SOUNDS__

#include "doomtype.h"
#include "umapinfo/string.h"

/* SoundFX struct. */
typedef struct sfxinfo_s
{
	/* Sfx singularity (only one at a time) */
	cc_bool     singularity;

	/* Sfx priority */
	int         priority;

	/* referenced sound if a link */
	struct sfxinfo_s* link;

	/* pitch if a link */
	int         pitch;

	/* volume if a link */
	int         volume;

	/* sound data */
	unsigned char* data;

	/* this is checked every second to see if sound */
	/* can be thrown out (if 0, then decrement, if -1, */
	/* then throw out, if > 0, then it is in use) */
	int         usefulness;

	/* lump number of sfx */
	int         lumpnum;
} sfxinfo_t;




typedef char audiolumpname_t[8+1];




/* Identifiers for all music in game. */

extern const StringView mus_e1m1;
extern const StringView mus_e1m2;
extern const StringView mus_e1m3;
extern const StringView mus_e1m4;
extern const StringView mus_e1m5;
extern const StringView mus_e1m6;
extern const StringView mus_e1m7;
extern const StringView mus_e1m8;
extern const StringView mus_e1m9;
extern const StringView mus_e2m1;
extern const StringView mus_e2m2;
extern const StringView mus_e2m3;
extern const StringView mus_e2m4;
extern const StringView mus_e2m5;
extern const StringView mus_e2m6;
extern const StringView mus_e2m7;
extern const StringView mus_e2m8;
extern const StringView mus_e2m9;
extern const StringView mus_e3m1;
extern const StringView mus_e3m2;
extern const StringView mus_e3m3;
extern const StringView mus_e3m4;
extern const StringView mus_e3m5;
extern const StringView mus_e3m6;
extern const StringView mus_e3m7;
extern const StringView mus_e3m8;
extern const StringView mus_e3m9;
extern const StringView mus_inter;
extern const StringView mus_intro;
extern const StringView mus_bunny;
extern const StringView mus_victor;
extern const StringView mus_introa;
extern const StringView mus_runnin;
extern const StringView mus_stalks;
extern const StringView mus_countd;
extern const StringView mus_betwee;
extern const StringView mus_doom;
extern const StringView mus_the_da;
extern const StringView mus_shawn;
extern const StringView mus_ddtblu;
extern const StringView mus_in_cit;
extern const StringView mus_dead;
extern const StringView mus_stlks2;
extern const StringView mus_theda2;
extern const StringView mus_doom2;
extern const StringView mus_ddtbl2;
extern const StringView mus_runni2;
extern const StringView mus_dead2;
extern const StringView mus_stlks3;
extern const StringView mus_romero;
extern const StringView mus_shawn2;
extern const StringView mus_messag;
extern const StringView mus_count2;
extern const StringView mus_ddtbl3;
extern const StringView mus_ampie;
extern const StringView mus_theda3;
extern const StringView mus_adrian;
extern const StringView mus_messg2;
extern const StringView mus_romer2;
extern const StringView mus_tense;
extern const StringView mus_shawn3;
extern const StringView mus_openin;
extern const StringView mus_evil;
extern const StringView mus_ultima;
extern const StringView mus_read_m;
extern const StringView mus_dm2ttl;
extern const StringView mus_dm2int;
/* Additional song slots for No Rest for the Living. */
extern const StringView mus_nrftl1;
extern const StringView mus_nrftl2;
extern const StringView mus_nrftl3;
extern const StringView mus_nrftl4;
extern const StringView mus_nrftl5;
extern const StringView mus_nrftl6;
extern const StringView mus_nrftl7;
extern const StringView mus_nrftl8;
extern const StringView mus_nrftl9;
/* Additional song slots for Thy Flesh Consumed. */
extern const StringView mus_e4m1;
extern const StringView mus_e4m2;
extern const StringView mus_e4m3;
extern const StringView mus_e4m4;
extern const StringView mus_e4m5;
extern const StringView mus_e4m6;
extern const StringView mus_e4m7;
extern const StringView mus_e4m8;
extern const StringView mus_e4m9;


/* Identifiers for all sfx in game. */

typedef enum
{
	sfx_None,
	sfx_pistol,
	sfx_shotgn,
	sfx_sgcock,
	sfx_dshtgn,
	sfx_dbopn,
	sfx_dbcls,
	sfx_dbload,
	sfx_plasma,
	sfx_bfg,
	sfx_sawup,
	sfx_sawidl,
	sfx_sawful,
	sfx_sawhit,
	sfx_rlaunc,
	sfx_rxplod,
	sfx_firsht,
	sfx_firxpl,
	sfx_pstart,
	sfx_pstop,
	sfx_doropn,
	sfx_dorcls,
	sfx_stnmov,
	sfx_swtchn,
	sfx_swtchx,
	sfx_plpain,
	sfx_dmpain,
	sfx_popain,
	sfx_vipain,
	sfx_mnpain,
	sfx_pepain,
	sfx_slop,
	sfx_itemup,
	sfx_wpnup,
	sfx_oof,
	sfx_telept,
	sfx_posit1,
	sfx_posit2,
	sfx_posit3,
	sfx_bgsit1,
	sfx_bgsit2,
	sfx_sgtsit,
	sfx_cacsit,
	sfx_brssit,
	sfx_cybsit,
	sfx_spisit,
	sfx_bspsit,
	sfx_kntsit,
	sfx_vilsit,
	sfx_mansit,
	sfx_pesit,
	sfx_sklatk,
	sfx_sgtatk,
	sfx_skepch,
	sfx_vilatk,
	sfx_claw,
	sfx_skeswg,
	sfx_pldeth,
	sfx_pdiehi,
	sfx_podth1,
	sfx_podth2,
	sfx_podth3,
	sfx_bgdth1,
	sfx_bgdth2,
	sfx_sgtdth,
	sfx_cacdth,
	sfx_skldth,
	sfx_brsdth,
	sfx_cybdth,
	sfx_spidth,
	sfx_bspdth,
	sfx_vildth,
	sfx_kntdth,
	sfx_pedth,
	sfx_skedth,
	sfx_posact,
	sfx_bgact,
	sfx_dmact,
	sfx_bspact,
	sfx_bspwlk,
	sfx_vilact,
	sfx_noway,
	sfx_barexp,
	sfx_punch,
	sfx_hoof,
	sfx_metal,
	sfx_chgun,
	sfx_tink,
	sfx_bdopn,
	sfx_bdcls,
	sfx_itmbk,
	sfx_flame,
	sfx_flamst,
	sfx_getpow,
	sfx_bospit,
	sfx_boscub,
	sfx_bossit,
	sfx_bospn,
	sfx_bosdth,
	sfx_manatk,
	sfx_mandth,
	sfx_sssit,
	sfx_ssdth,
	sfx_keenpn,
	sfx_keendt,
	sfx_skeact,
	sfx_skesit,
	sfx_skeatk,
	sfx_radio,
	NUMSFX
} sfxenum_t;

/* SFX states */
extern sfxinfo_t        S_sfx[NUMSFX - 1];

/* the complete set of sound effects */
extern const audiolumpname_t      S_sfxnames[NUMSFX - 1];

#endif

