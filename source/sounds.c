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
        Created by a sound utility.
        Kept as a sample, DOOM2 sounds.

******************************************************************************/


#include <stddef.h>

#include "doomtype.h"
#include "sounds.h"

/* Information about all the music */

const StringView mus_e1m1 = STRING_VIEW_INITIALISER("d_e1m1");
const StringView mus_e1m2 = STRING_VIEW_INITIALISER("d_e1m2");
const StringView mus_e1m3 = STRING_VIEW_INITIALISER("d_e1m3");
const StringView mus_e1m4 = STRING_VIEW_INITIALISER("d_e1m4");
const StringView mus_e1m5 = STRING_VIEW_INITIALISER("d_e1m5");
const StringView mus_e1m6 = STRING_VIEW_INITIALISER("d_e1m6");
const StringView mus_e1m7 = STRING_VIEW_INITIALISER("d_e1m7");
const StringView mus_e1m8 = STRING_VIEW_INITIALISER("d_e1m8");
const StringView mus_e1m9 = STRING_VIEW_INITIALISER("d_e1m9");
const StringView mus_e2m1 = STRING_VIEW_INITIALISER("d_e2m1");
const StringView mus_e2m2 = STRING_VIEW_INITIALISER("d_e2m2");
const StringView mus_e2m3 = STRING_VIEW_INITIALISER("d_e2m3");
const StringView mus_e2m4 = STRING_VIEW_INITIALISER("d_e2m4");
const StringView mus_e2m5 = STRING_VIEW_INITIALISER("d_e2m5");
const StringView mus_e2m6 = STRING_VIEW_INITIALISER("d_e2m6");
const StringView mus_e2m7 = STRING_VIEW_INITIALISER("d_e2m7");
const StringView mus_e2m8 = STRING_VIEW_INITIALISER("d_e2m8");
const StringView mus_e2m9 = STRING_VIEW_INITIALISER("d_e2m9");
const StringView mus_e3m1 = STRING_VIEW_INITIALISER("d_e3m1");
const StringView mus_e3m2 = STRING_VIEW_INITIALISER("d_e3m2");
const StringView mus_e3m3 = STRING_VIEW_INITIALISER("d_e3m3");
const StringView mus_e3m4 = STRING_VIEW_INITIALISER("d_e3m4");
const StringView mus_e3m5 = STRING_VIEW_INITIALISER("d_e3m5");
const StringView mus_e3m6 = STRING_VIEW_INITIALISER("d_e3m6");
const StringView mus_e3m7 = STRING_VIEW_INITIALISER("d_e3m7");
const StringView mus_e3m8 = STRING_VIEW_INITIALISER("d_e3m8");
const StringView mus_e3m9 = STRING_VIEW_INITIALISER("d_e3m9");
const StringView mus_inter = STRING_VIEW_INITIALISER("d_inter");
const StringView mus_intro = STRING_VIEW_INITIALISER("d_intro");
const StringView mus_bunny = STRING_VIEW_INITIALISER("d_bunny");
const StringView mus_victor = STRING_VIEW_INITIALISER("d_victor");
const StringView mus_introa = STRING_VIEW_INITIALISER("d_introa");
const StringView mus_runnin = STRING_VIEW_INITIALISER("d_runnin");
const StringView mus_stalks = STRING_VIEW_INITIALISER("d_stalks");
const StringView mus_countd = STRING_VIEW_INITIALISER("d_countd");
const StringView mus_betwee = STRING_VIEW_INITIALISER("d_betwee");
const StringView mus_doom = STRING_VIEW_INITIALISER("d_doom");
const StringView mus_the_da = STRING_VIEW_INITIALISER("d_the_da");
const StringView mus_shawn = STRING_VIEW_INITIALISER("d_shawn");
const StringView mus_ddtblu = STRING_VIEW_INITIALISER("d_ddtblu");
const StringView mus_in_cit = STRING_VIEW_INITIALISER("d_in_cit");
const StringView mus_dead = STRING_VIEW_INITIALISER("d_dead");
const StringView mus_stlks2 = STRING_VIEW_INITIALISER("d_stlks2");
const StringView mus_theda2 = STRING_VIEW_INITIALISER("d_theda2");
const StringView mus_doom2 = STRING_VIEW_INITIALISER("d_doom2");
const StringView mus_ddtbl2 = STRING_VIEW_INITIALISER("d_ddtbl2");
const StringView mus_runni2 = STRING_VIEW_INITIALISER("d_runni2");
const StringView mus_dead2 = STRING_VIEW_INITIALISER("d_dead2");
const StringView mus_stlks3 = STRING_VIEW_INITIALISER("d_stlks3");
const StringView mus_romero = STRING_VIEW_INITIALISER("d_romero");
const StringView mus_shawn2 = STRING_VIEW_INITIALISER("d_shawn2");
const StringView mus_messag = STRING_VIEW_INITIALISER("d_messag");
const StringView mus_count2 = STRING_VIEW_INITIALISER("d_count2");
const StringView mus_ddtbl3 = STRING_VIEW_INITIALISER("d_ddtbl3");
const StringView mus_ampie = STRING_VIEW_INITIALISER("d_ampie");
const StringView mus_theda3 = STRING_VIEW_INITIALISER("d_theda3");
const StringView mus_adrian = STRING_VIEW_INITIALISER("d_adrian");
const StringView mus_messg2 = STRING_VIEW_INITIALISER("d_messg2");
const StringView mus_romer2 = STRING_VIEW_INITIALISER("d_romer2");
const StringView mus_tense = STRING_VIEW_INITIALISER("d_tense");
const StringView mus_shawn3 = STRING_VIEW_INITIALISER("d_shawn3");
const StringView mus_openin = STRING_VIEW_INITIALISER("d_openin");
const StringView mus_evil = STRING_VIEW_INITIALISER("d_evil");
const StringView mus_ultima = STRING_VIEW_INITIALISER("d_ultima");
const StringView mus_read_m = STRING_VIEW_INITIALISER("d_read_m");
const StringView mus_dm2ttl = STRING_VIEW_INITIALISER("d_dm2ttl");
const StringView mus_dm2int = STRING_VIEW_INITIALISER("d_dm2int");
/* Additional song slots for No Rest for the Living. */
const StringView mus_nrftl1 = STRING_VIEW_INITIALISER("d_nrftl1");
const StringView mus_nrftl2 = STRING_VIEW_INITIALISER("d_nrftl2");
const StringView mus_nrftl3 = STRING_VIEW_INITIALISER("d_nrftl3");
const StringView mus_nrftl4 = STRING_VIEW_INITIALISER("d_nrftl4");
const StringView mus_nrftl5 = STRING_VIEW_INITIALISER("d_nrftl5");
const StringView mus_nrftl6 = STRING_VIEW_INITIALISER("d_nrftl6");
const StringView mus_nrftl7 = STRING_VIEW_INITIALISER("d_nrftl7");
const StringView mus_nrftl8 = STRING_VIEW_INITIALISER("d_nrftl8");
const StringView mus_nrftl9 = STRING_VIEW_INITIALISER("d_nrftl9");
/* Additional song slots for Thy Flesh Consumed. */
const StringView mus_e4m1 = STRING_VIEW_INITIALISER("d_e4m1");
const StringView mus_e4m2 = STRING_VIEW_INITIALISER("d_e4m2");
const StringView mus_e4m3 = STRING_VIEW_INITIALISER("d_e4m3");
const StringView mus_e4m4 = STRING_VIEW_INITIALISER("d_e4m4");
const StringView mus_e4m5 = STRING_VIEW_INITIALISER("d_e4m5");
const StringView mus_e4m6 = STRING_VIEW_INITIALISER("d_e4m6");
const StringView mus_e4m7 = STRING_VIEW_INITIALISER("d_e4m7");
const StringView mus_e4m8 = STRING_VIEW_INITIALISER("d_e4m8");
const StringView mus_e4m9 = STRING_VIEW_INITIALISER("d_e4m9");


const audiolumpname_t S_sfxnames[] =
{
	"dspistol",
	"dsshotgn",
	"dssgcock",
	"dsdshtgn",
	"dsdbopn",
	"dsdbcls",
	"dsdbload",
	"dsplasma",
	"dsbfg",
	"dssawup",
	"dssawidl",
	"dssawful",
	"dssawhit",
	"dsrlaunc",
	"dsrxplod",
	"dsfirsht",
	"dsfirxpl",
	"dspstart",
	"dspstop",
	"dsdoropn",
	"dsdorcls",
	"dsstnmov",
	"dsswtchn",
	"dsswtchx",
	"dsplpain",
	"dsdmpain",
	"dspopain",
	"dsvipain",
	"dsmnpain",
	"dspepain",
	"dsslop",
	"dsitemup",
	"dswpnup",
	"dsoof",
	"dstelept",
	"dsposit1",
	"dsposit2",
	"dsposit3",
	"dsbgsit1",
	"dsbgsit2",
	"dssgtsit",
	"dscacsit",
	"dsbrssit",
	"dscybsit",
	"dsspisit",
	"dsbspsit",
	"dskntsit",
	"dsvilsit",
	"dsmansit",
	"dspesit",
	"dssklatk",
	"dssgtatk",
	"dsskepch",
	"dsvilatk",
	"dsclaw",
	"dsskeswg",
	"dspldeth",
	"dspdiehi",
	"dspodth1",
	"dspodth2",
	"dspodth3",
	"dsbgdth1",
	"dsbgdth2",
	"dssgtdth",
	"dscacdth",
	"dsskldth",
	"dsbrsdth",
	"dscybdth",
	"dsspidth",
	"dsbspdth",
	"dsvildth",
	"dskntdth",
	"dspedth",
	"dsskedth",
	"dsposact",
	"dsbgact",
	"dsdmact",
	"dsbspact",
	"dsbspwlk",
	"dsvilact",
	"dsnoway",
	"dsbarexp",
	"dspunch",
	"dshoof",
	"dsmetal",
	"dschgun",
	"dstink",
	"dsbdopn",
	"dsbdcls",
	"dsitmbk",
	"dsflame",
	"dsflamst",
	"dsgetpow",
	"dsbospit",
	"dsboscub",
	"dsbossit",
	"dsbospn",
	"dsbosdth",
	"dsmanatk",
	"dsmandth",
	"dssssit",
	"dsssdth",
	"dskeenpn",
	"dskeendt",
	"dsskeact",
	"dsskesit",
	"dsskeatk",
	"dsradio"
};


/* Information about all the sfx */

sfxinfo_t S_sfx[] =
{
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 118, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 119, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 78, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 78, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 78, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 78, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 78, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 96, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 98, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 94, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 92, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 90, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 90, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 90, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 90, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 90, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 90, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 120, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 120, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 120, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_true, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 78, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 60, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 64, &S_sfx[sfx_pistol], 150, 0, NULL, 0, 0 },
	{ cc_false, 60, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 100, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 32, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 60, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 70, NULL, -1, -1, NULL, 0, 0 },
	{ cc_false, 60, NULL, -1, -1, NULL, 0, 0 }
};

