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

   DESCRIPTION:  none

******************************************************************************/


#include <stdio.h>
#include <stdlib.h>

#include "i_system.h"
#include "i_sound.h"
#include "sounds.h"
#include "s_sound.h"

#include "z_zone.h"
#include "m_random.h"
#include "m_misc.h"
#include "w_wad.h"

#include "doomdef.h"
#include "p_local.h"

#include "doomstat.h"


/* Purpose? */
/* const char snd_prefixen[] */
/* = { 'P', 'P', 'A', 'S', 'S', 'S', 'M', 'M', 'M', 'S', 'S', 'S' }; */

/* when to clip out sounds */
/* Does not fit the large outdoor areas. */
#define S_CLIPPING_DIST         (1200*0x10000)

/* Distance tp origin when sounds should be maxed out. */
/* This should relate to movement clipping resolution */
/* (see BLOCKMAP handling). */
/* Originally: (200*0x10000). */
#define S_CLOSE_DIST            (160*0x10000)


#define S_ATTENUATOR            ((S_CLIPPING_DIST-S_CLOSE_DIST)>>FRACBITS)

/* Adjustable by menu. */
/* #define NORM_VOLUME                  snd_MaxVolume */

#define NORM_PITCH              128
#define NORM_SEP                128

/* #define S_PITCH_PERTURB              1 */
#define S_STEREO_SWING          (96*0x10000)

/* percent attenuation from front to back */
/* #define S_IFRACVOL           30 */

/* #define NA                   0 */
/* #define S_NUMCHANNELS                2 */


/* Current music/sfx card - index useless */
/*  w/o a reference LUT in a sound module. */
/* extern int snd_MusicDevice; */
/* extern int snd_SfxDevice; */
/* Config file? Same disclaimer as above. */
/* extern int snd_DesiredMusicDevice; */
/* extern int snd_DesiredSfxDevice; */



typedef struct
{
	/* sound information (if null, channel avail.) */
	sfxinfo_t*          sfxinfo;

	/* origin of sound */
	const mobj_t*       origin;

	/* handle of the sound being played */
	int                 handle;

} channel_t;


/* the set of channels available */
static channel_t*       channels;

/* Maximum volume of a sound effect. */
/* Internal default is max out of 0-127. */
static int              snd_SfxVolume;



/* whether songs are mus_paused */
static cc_bool          mus_paused;

/* music currently being played */
static int              mus_playing;
static void*            mus_playing_data;

static int              nextcleanup;



/* Internals. */
static int
S_getChannel
( const mobj_t* origin,
  sfxinfo_t*    sfxinfo );


static int
S_AdjustSoundParams
( const mobj_t* listener,
  const mobj_t* source,
  int*          vol,
  int*          sep );

static void S_StopChannel(int cnum);



/* Initializes sound stuff, including volume */
/* Sets channels, SFX and music volume, */
/*  allocates channel buffer, sets S_sfx lookup. */
void S_Init
( int           sfxVolume,
  int           musicVolume )
{
	int           i;

	I_Info("S_Init: default sfx volume %d\n", sfxVolume);

	I_SetChannels(numChannels);

	S_SetSfxVolume(sfxVolume);
	S_SetMusicVolume(musicVolume);

	/* Allocating the internal channels for mixing */
	/* (the maximum numer of sounds rendered */
	/* simultaneously) within zone memory. */
	channels =
		(channel_t *) Z_Malloc(numChannels*sizeof(channel_t), PU_STATIC, NULL);

	/* Free all channels for use */
	for (i=0 ; i<numChannels ; i++)
		channels[i].sfxinfo = NULL;

	/* no sounds are playing, and they are not mus_paused */
	mus_paused = cc_false;

	/* Note that sounds have not been cached (yet). */
	for (i=0 ; i<(int)CC_COUNT_OF(S_sfx) ; i++)
		S_sfx[i].lumpnum = S_sfx[i].usefulness = -1;
}




/* Per level startup code. */
/* Kills playing sounds at start of level, */
/*  determines music if any, changes music. */
void S_Start(void)
{
	int cnum;
	const StringView* mnum;

	/* kill all playing sounds at start of level */
	/*  (trust me - a good idea) */
	for (cnum=0 ; cnum<numChannels ; cnum++)
		if (channels[cnum].sfxinfo)
			S_StopChannel(cnum);

	/* start new music for the level */
	mus_paused = 0;

	if (gamemode == commercial)
	{
		static const StringView* tracks_doom_2[] =
		{
			&mus_runnin,
			&mus_stalks,
			&mus_countd,
			&mus_betwee,
			&mus_doom,
			&mus_the_da,
			&mus_shawn,
			&mus_ddtblu,
			&mus_in_cit,
			&mus_dead,
			&mus_stlks2,
			&mus_theda2,
			&mus_doom2,
			&mus_ddtbl2,
			&mus_runni2,
			&mus_dead2,
			&mus_stlks3,
			&mus_romero,
			&mus_shawn2,
			&mus_messag,
			&mus_count2,
			&mus_ddtbl3,
			&mus_ampie,
			&mus_theda3,
			&mus_adrian,
			&mus_messg2,
			&mus_romer2,
			&mus_tense,
			&mus_shawn3,
			&mus_openin,
			&mus_evil,
			&mus_ultima
		};

		static const StringView* tracks_no_rest_for_the_living_standard[] =
		{
			&mus_messag, /* Level 1: The Earth Base */
			&mus_ddtblu, /* Level 2: The Pain Labs */
			&mus_doom  , /* Level 3: Canyon of the Dead */
			&mus_shawn , /* Level 4: Hell Mountain */
			&mus_in_cit, /* Level 5: Vivisection */
			&mus_the_da, /* Level 6: Inferno of Blood */
			&mus_in_cit, /* Level 7: Baron's Banquet */
			&mus_shawn , /* Level 8: Tomb of Malevolence */
			&mus_ddtblu  /* Level 9: March of the Demons */
		};

		static const StringView* tracks_no_rest_for_the_living_custom[] =
		{
			&mus_nrftl1, /* Level 1: The Earth Base */
			&mus_nrftl2, /* Level 2: The Pain Labs */
			&mus_nrftl3, /* Level 3: Canyon of the Dead */
			&mus_nrftl4, /* Level 4: Hell Mountain */
			&mus_nrftl5, /* Level 5: Vivisection */
			&mus_nrftl6, /* Level 6: Inferno of Blood */
			&mus_nrftl7, /* Level 7: Baron's Banquet */
			&mus_nrftl8, /* Level 8: Tomb of Malevolence */
			&mus_nrftl9  /* Level 9: March of the Demons */
		};

		if (gamemission == pack_nerve && gamemap-1 < CC_COUNT_OF(tracks_no_rest_for_the_living_standard))
		{
			/* No Rest for the Living. */

			/* Try to load custom MIDIs first, fall-back on default ones otherwise. */
			/* This is needed for compatibility with the No Rest for the Living Community MIDI Pack. */
			/* TODO: Consider removing this when UMAPINFO support is added, since it makes this redundant. */
			mnum = tracks_no_rest_for_the_living_custom[gamemap - 1];

			if (S_GetLumpNumForMusic(mnum) == -1)
				mnum = tracks_no_rest_for_the_living_standard[gamemap - 1];
		}
		else
		{
			/* Doom II. */
			mnum = tracks_doom_2[gamemap - 1];
		}
	}
	else
	{
		static const StringView* tracks_doom[] =
		{
			&mus_e1m1,
			&mus_e1m2,
			&mus_e1m3,
			&mus_e1m4,
			&mus_e1m5,
			&mus_e1m6,
			&mus_e1m7,
			&mus_e1m8,
			&mus_e1m9,
			&mus_e2m1,
			&mus_e2m2,
			&mus_e2m3,
			&mus_e2m4,
			&mus_e2m5,
			&mus_e2m6,
			&mus_e2m7,
			&mus_e2m8,
			&mus_e2m9,
			&mus_e3m1,
			&mus_e3m2,
			&mus_e3m3,
			&mus_e3m4,
			&mus_e3m5,
			&mus_e3m6,
			&mus_e3m7,
			&mus_e3m8,
			&mus_e3m9,
			&mus_inter,
			&mus_intro,
			&mus_bunny,
			&mus_victor,
			&mus_introa
		};

		static const StringView* tracks_thy_flesh_consumed_standard[] =
		{
			/* Song - Who? - Where? */

			&mus_e3m4, /* American     e4m1 */
			&mus_e3m2, /* Romero       e4m2 */
			&mus_e3m3, /* Shawn        e4m3 */
			&mus_e1m5, /* American     e4m4 */
			&mus_e2m7, /* Tim          e4m5 */
			&mus_e2m4, /* Romero       e4m6 */
			&mus_e2m6, /* J.Anderson   e4m7 CHIRON.WAD */
			&mus_e2m5, /* Shawn        e4m8 */
			&mus_e1m9  /* Tim          e4m9 */
		};

		static const StringView* tracks_thy_flesh_consumed_custom[] =
		{
			/* Song - Who? - Where? */

			&mus_e4m1, /* American     e4m1 */
			&mus_e4m2, /* Romero       e4m2 */
			&mus_e4m3, /* Shawn        e4m3 */
			&mus_e4m4, /* American     e4m4 */
			&mus_e4m5, /* Tim          e4m5 */
			&mus_e4m6, /* Romero       e4m6 */
			&mus_e4m7, /* J.Anderson   e4m7 CHIRON.WAD */
			&mus_e4m8, /* Shawn        e4m8 */
			&mus_e4m9  /* Tim          e4m9 */
		};

		if (gameepisode == 4)
		{
			/* Thy Flesh Consumed. */

			/* Try to load custom MIDIs first, fall-back on default ones otherwise. */
			/* This is needed for compatibility with the Ultimate MIDI Pack. */
			/* TODO: Consider removing this when UMAPINFO support is added, since it makes this redundant. */
			mnum = tracks_thy_flesh_consumed_custom[gamemap - 1];

			if (S_GetLumpNumForMusic(mnum) == -1)
				mnum = tracks_thy_flesh_consumed_standard[gamemap - 1];
		}
		else
		{
			/* Doom. */
			mnum = tracks_doom[(gameepisode-1)*9 + gamemap-1];
		}
	}

	/* HACK FOR COMMERCIAL */
	/*  if (commercial && mnum > mus_e3m9) */
	/*      mnum -= mus_e3m9; */

	S_ChangeMusic(mnum, cc_true);

	nextcleanup = 15;
}





void
S_StartSoundAtVolume
( const mobj_t* origin,
  int           sfx_id,
  int           volume )
{

	int           rc;
	int           sep;
	int           pitch;
	sfxinfo_t*    sfx;
	int           cnum;


	/* Debug. */
	/*I_Info("S_StartSoundAtVolume: playing sound %d (%s)\n",
				sfx_id, S_sfxnames[sfx_id-1] );*/

#ifdef RANGECHECK
	/* check for bogus sound # */
	if (sfx_id < 1 || sfx_id > NUMSFX)
		I_Error("Bad sfx #: %d", sfx_id);
#endif

	sfx = &S_sfx[sfx_id-1];

	/* Initialize sound parameters */
	if (sfx->link)
	{
		pitch = sfx->pitch;
		volume += sfx->volume;

		if (volume < 1)
			return;

		if (volume > snd_SfxVolume)
			volume = snd_SfxVolume;
	}
	else
	{
		pitch = NORM_PITCH;
	}


	/* Check to see if it is audible, */
	/*  and if not, modify the params */
	if (origin && origin != players[consoleplayer].mo)
	{
		rc = S_AdjustSoundParams(players[consoleplayer].mo,
		                         origin,
		                         &volume,
		                         &sep);

		if ( origin->x == players[consoleplayer].mo->x
		  && origin->y == players[consoleplayer].mo->y)
		{
			sep = NORM_SEP;
		}

		if (!rc)
			return;
	}
	else
	{
		sep = NORM_SEP;
	}

	/* hacks to vary the sfx pitches */
	if (sfx_id >= sfx_sawup
	    && sfx_id <= sfx_sawhit)
	{
		pitch += 8 - (M_Random()&15);

		if (pitch<0)
			pitch = 0;
		else if (pitch>255)
			pitch = 255;
	}
	else if (sfx_id != sfx_itemup
	      && sfx_id != sfx_tink)
	{
		pitch += 16 - (M_Random()&31);

		if (pitch<0)
			pitch = 0;
		else if (pitch>255)
			pitch = 255;
	}

	/* kill old sound */
	S_StopSound(origin);

	/* try to find a channel */
	cnum = S_getChannel(origin, sfx);

	if (cnum<0)
		return;

	/* This is supposed to handle the loading/caching. */
	/* For some odd reason, the caching is done nearly */
	/*  each time the sound is needed? */

	/* get lumpnum if necessary */
	if (sfx->lumpnum < 0)
		sfx->lumpnum = W_CheckNumForName(S_sfxnames[sfx_id-1]);

	/* cache data if necessary */
	if (sfx->data == NULL)
	{
		sfx->data = (unsigned char*) W_CacheLumpNum(sfx->lumpnum, PU_STATIC);
		/* I_Info(*/
		/*       "S_StartSoundAtVolume: loading %d (lump %d) : 0x%x\n", */
		/*       sfx_id, sfx->lumpnum, (int)sfx->data ); */
	}

	/* increase the usefulness */
	if (sfx->usefulness++ < 0)
		sfx->usefulness = 1;

	/* Assigns the handle to one of the channels in the */
	/*  mix/output buffer. */
	channels[cnum].handle = I_StartSound(sfx_id,
	                                     sfx->data,
	                                     volume,
	                                     sep,
	                                     pitch);
}

void
S_StartSound
( const mobj_t* origin,
  int           sfx_id )
{
	S_StartSoundAtVolume(origin, sfx_id, snd_SfxVolume);
}




void S_StopSound(const mobj_t *origin)
{

	int cnum;

	for (cnum=0 ; cnum<numChannels ; cnum++)
	{
		if (channels[cnum].sfxinfo && channels[cnum].origin == origin)
		{
			S_StopChannel(cnum);
			break;
		}
	}
}









/* Stop and resume music, during game PAUSE. */
void S_PauseSound(void)
{
	if (mus_playing != -1 && !mus_paused)
	{
		I_PauseSong();
		mus_paused = cc_true;
	}
}

void S_ResumeSound(void)
{
	if (mus_playing != -1 && mus_paused)
	{
		I_ResumeSong();
		mus_paused = cc_false;
	}
}


/* Updates music & sounds */
void S_UpdateSounds(const mobj_t* listener)
{
	int         audible;
	int         cnum;
	int         volume;
	int         sep;
	int         pitch;
	int         i;
	const sfxinfo_t*    sfx;
	const channel_t*    c;

	if (gametic > nextcleanup)
	{
		for (i=0 ; i<(int)CC_COUNT_OF(S_sfx) ; i++)
		{
			if (S_sfx[i].usefulness < 1
				&& S_sfx[i].usefulness > -1)
			{
				if (--S_sfx[i].usefulness == -1)
				{
					Z_ChangeTag(S_sfx[i].data, PU_CACHE);
					S_sfx[i].data = NULL;
				}
			}
		}
		nextcleanup = gametic + 15;
	}

	for (cnum=0 ; cnum<numChannels ; cnum++)
	{
		c = &channels[cnum];
		sfx = c->sfxinfo;

		if (c->sfxinfo)
		{
			if (I_SoundIsPlaying(c->handle))
			{
				/* initialize parameters */
				volume = snd_SfxVolume;
				pitch = NORM_PITCH;
				sep = NORM_SEP;

				if (sfx->link)
				{
					pitch = sfx->pitch;
					volume += sfx->volume;
					if (volume < 1)
					{
						S_StopChannel(cnum);
						continue;
					}
					else if (volume > snd_SfxVolume)
					{
						volume = snd_SfxVolume;
					}
				}

				/* check non-local sounds for distance clipping */
				/*  or modify their params */
				if (c->origin && listener != c->origin)
				{
					audible = S_AdjustSoundParams(listener,
												  c->origin,
												  &volume,
												  &sep);

					if (!audible)
					{
						S_StopChannel(cnum);
					}
					else
						I_UpdateSoundParams(c->handle, volume, sep, pitch);
				}
			}
			else
			{
				/* if channel is allocated but sound has stopped, */
				/*  free it */
				S_StopChannel(cnum);
			}
		}
	}
	/* kill music if it is a single-play && finished */
	/* if (mus_playing != -1 */
	/*      && !I_QrySongPlaying() */
	/*      && !mus_paused ) */
	/* S_StopMusic(); */
}

static int ComputeVolume(int volume)
{
#ifdef RANGECHECK
	if (volume < 0 || volume > 15)
		I_Error("Attempt to set music volume at %d", volume);
#endif
	volume = (volume * S_MAX_VOLUME) / 15;

	/* Make volume logarithmic, for even volume scaling. */
	volume = (volume * volume) / S_MAX_VOLUME;

	return volume;
}

void S_SetMusicVolume(int volume)
{
	I_SetMusicVolume(ComputeVolume(volume));
}

void S_SetSfxVolume(int volume)
{
	snd_SfxVolume = ComputeVolume(volume);
}

/* Starts some music with the music id found in sounds.h. */
void S_StartMusic(const StringView* music)
{
	S_ChangeMusic(music, cc_false);
}

int S_GetLumpNumForMusic(const StringView* const music)
{
	return W_CheckNumForStringView(music);
}

void
S_ChangeMusic
( const StringView*     music,
  cc_bool               looping )
{
	/* get lumpnum */
	int lumpnum = S_GetLumpNumForMusic(music);

	if (lumpnum == -1)
		return;

	if (mus_playing == lumpnum)
		return;

	/* shutdown old music */
	S_StopMusic();

	/* load & register it */
	mus_playing_data = W_CacheLumpNum(lumpnum, PU_STATIC);
	I_RegisterSong(mus_playing_data, W_LumpLength(lumpnum));

	/* play it */
	I_PlaySong(looping);

	mus_playing = lumpnum;
}


void S_StopMusic(void)
{
	if (mus_playing != -1)
	{
		if (mus_paused)
			I_ResumeSong();

		I_StopSong();
		I_UnRegisterSong();

		if (mus_playing_data != NULL)
		{
			Z_ChangeTag(mus_playing_data, PU_CACHE);
			mus_playing_data = NULL;
		}

		mus_playing = -1;
	}
}




static void S_StopChannel(int cnum)
{
	channel_t*  c = &channels[cnum];

	if (c->sfxinfo != NULL)
	{
		/* stop the sound playing */
		if (I_SoundIsPlaying(c->handle))
			I_StopSound(c->handle);

		/* degrade usefulness of sound data */
		c->sfxinfo->usefulness--;

		c->sfxinfo = NULL;
	}
}



/* Changes volume, stereo-separation, and pitch variables */
/*  from the norm of a sound effect to be played. */
/* If the sound is not audible, returns a 0. */
/* Otherwise, modifies parameters and returns 1. */
static int
S_AdjustSoundParams
( const mobj_t* listener,
  const mobj_t* source,
  int*          vol,
  int*          sep )
{
	fixed_t     approx_dist;
	fixed_t     adx;
	fixed_t     ady;
	angle_t     angle;

	/* calculate the distance to sound origin */
	/*  and clip it if necessary */
	adx = abs(listener->x - source->x);
	ady = abs(listener->y - source->y);

	/* From _GG1_ p.428. Appox. eucledian distance fast. */
	approx_dist = adx + ady - ((adx < ady ? adx : ady)>>1);

	if ((gamemode == commercial || gamemap != 8)
		&& approx_dist > S_CLIPPING_DIST)
	{
		return 0;
	}

	/* angle of source to listener */
	angle = R_PointToAngle2(listener->x,
							listener->y,
							source->x,
							source->y);

	if (angle > listener->angle)
		angle = angle - listener->angle;
	else
		angle = angle + (0xffffffff - listener->angle);

	angle >>= ANGLETOFINESHIFT;

	/* stereo separation */
	*sep = 128 - (FixedMul(S_STEREO_SWING,finesine[angle])>>FRACBITS);

	/* volume calculation */
	if (approx_dist < S_CLOSE_DIST)
	{
		*vol = snd_SfxVolume;
	}
	else if (gamemode != commercial && gamemap == 8) /* This originally didn't check the game mode. */
	{
		const int minimum = 15;

		/* See https://doomwiki.org/wiki/Sound_effects_behave_differently_on_level_8 */
		if (approx_dist > S_CLIPPING_DIST)
			approx_dist = S_CLIPPING_DIST;

		*vol = minimum + ((snd_SfxVolume-minimum > 0 ? snd_SfxVolume-minimum : 0)
					*((S_CLIPPING_DIST - approx_dist)>>FRACBITS))
			/ S_ATTENUATOR;
	}
	else
	{
		/* distance effect */
		*vol = (snd_SfxVolume
				* ((S_CLIPPING_DIST - approx_dist)>>FRACBITS))
			/ S_ATTENUATOR;
	}

	return (*vol > 0);
}




/* S_getChannel : */
/*   If none available, return -1.  Otherwise channel #. */
static int
S_getChannel
( const mobj_t* origin,
  sfxinfo_t*    sfxinfo )
{
	/* channel number to use */
	int         cnum;

	channel_t*  c;

	/* Find an open channel */
	for (cnum=0 ; cnum<numChannels ; cnum++)
	{
		if (!channels[cnum].sfxinfo)
			break;
		else if (origin &&  channels[cnum].origin ==  origin)
		{
			S_StopChannel(cnum);
			break;
		}
	}

	/* None available */
	if (cnum == numChannels)
	{
		/* Look for lower priority */
		for (cnum=0 ; cnum<numChannels ; cnum++)
			if (channels[cnum].sfxinfo->priority >= sfxinfo->priority) break;

		if (cnum == numChannels)
		{
			/* FUCK!  No lower priority.  Sorry, Charlie. */
			return -1;
		}
		else
		{
			/* Otherwise, kick out lower priority. */
			S_StopChannel(cnum);
		}
	}

	c = &channels[cnum];

	/* channel is decided to be cnum. */
	c->sfxinfo = sfxinfo;
	c->origin = origin;

	return cnum;
}




