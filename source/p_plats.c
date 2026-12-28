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
        Plats (i.e. elevator platforms) code, raising/lowering.

******************************************************************************/

#include "i_system.h"
#include "z_zone.h"
#include "m_random.h"

#include "doomdef.h"
#include "p_local.h"

#include "s_sound.h"

/* State. */
#include "doomstat.h"
#include "r_state.h"

/* Data. */
#include "sounds.h"


plat_t*         activeplats[MAXPLATS];



/* Move a plat up and down */
void T_PlatRaise(plat_t* plat)
{
	result_e    res;

	switch(plat->status)
	{
	case plat_up:
		res = T_MovePlane(plat->sector,
						  plat->speed,
						  plat->high,
						  plat->crush,0,1);

		if (plat->type == plattype_raiseAndChange
			|| plat->type == plattype_raiseToNearestAndChange)
		{
			if (!(leveltime&7))
				S_StartSound((mobj_t *)&plat->sector->soundorg,
							 sfx_stnmov);
		}


		if (res == result_crushed && (!plat->crush))
		{
			plat->count = plat->wait;
			plat->status = plat_down;
			S_StartSound((mobj_t *)&plat->sector->soundorg,
						 sfx_pstart);
		}
		else
		{
			if (res == result_pastdest)
			{
				plat->count = plat->wait;
				plat->status = plat_waiting;
				S_StartSound((mobj_t *)&plat->sector->soundorg,
							 sfx_pstop);

				switch(plat->type)
				{
				case plattype_blazeDWUS:
				case plattype_downWaitUpStay:
					P_RemoveActivePlat(plat);
					break;

				case plattype_raiseAndChange:
				case plattype_raiseToNearestAndChange:
					P_RemoveActivePlat(plat);
					break;

				default:
					break;
				}
			}
		}
		break;

	case      plat_down:
		res = T_MovePlane(plat->sector,plat->speed,plat->low,cc_false,0,-1);

		if (res == result_pastdest)
		{
			plat->count = plat->wait;
			plat->status = plat_waiting;
			S_StartSound((mobj_t *)&plat->sector->soundorg,sfx_pstop);
		}
		break;

	case      plat_waiting:
		if (!--plat->count)
		{
			if (plat->sector->floorheight == plat->low)
				plat->status = plat_up;
			else
				plat->status = plat_down;
			S_StartSound((mobj_t *)&plat->sector->soundorg,sfx_pstart);
		}
	case      plat_in_stasis:
		break;
	}
}


/* Do Platforms */
/*  "amount" is only used for SOME platforms. */
cc_bool
EV_DoPlat
( line_t*       line,
  plattype_e    type,
  int           amount )
{
	plat_t*     plat;
	int         secnum;
	int         rtn;
	sector_t*   sec;

	secnum = -1;
	rtn = cc_false;


	/*  Activate all <type> plats that are in_stasis */
	switch(type)
	{
	case plattype_perpetualRaise:
		P_ActivateInStasis(line->tag);
		break;

	default:
		break;
	}

	while ((secnum = P_FindSectorFromLineTag(line,secnum)) >= 0)
	{
		sec = &sectors[secnum];

		if (sec->specialdata)
			continue;

		/* Find lowest & highest floors around sector */
		rtn = cc_true;
		plat = (plat_t*)Z_Malloc( sizeof(*plat), PU_LEVEL, NULL);
		P_AddThinker(&plat->thinker);

		plat->type = type;
		plat->sector = sec;
		plat->sector->specialdata = plat;
		plat->thinker.function.acp1 = (actionf_p1) T_PlatRaise;
		plat->crush = cc_false;
		plat->tag = line->tag;

		switch(type)
		{
		case plattype_raiseToNearestAndChange:
			plat->speed = PLATSPEED/2;
			sec->floorpic = sides[line->sidenum[0]].sector->floorpic;
			plat->high = P_FindNextHighestFloor(sec,sec->floorheight);
			plat->wait = 0;
			plat->status = plat_up;
			/* NO MORE DAMAGE, IF APPLICABLE */
			sec->special = 0;

			S_StartSound((mobj_t *)&sec->soundorg,sfx_stnmov);
			break;

		case plattype_raiseAndChange:
			plat->speed = PLATSPEED/2;
			sec->floorpic = sides[line->sidenum[0]].sector->floorpic;
			plat->high = sec->floorheight + amount*FRACUNIT;
			plat->wait = 0;
			plat->status = plat_up;

			S_StartSound((mobj_t *)&sec->soundorg,sfx_stnmov);
			break;

		case plattype_downWaitUpStay:
			plat->speed = PLATSPEED * 4;
			plat->low = P_FindLowestFloorSurrounding(sec);

			if (plat->low > sec->floorheight)
				plat->low = sec->floorheight;

			plat->high = sec->floorheight;
			plat->wait = TICRATE*PLATWAIT;
			plat->status = plat_down;
			S_StartSound((mobj_t *)&sec->soundorg,sfx_pstart);
			break;

		case plattype_blazeDWUS:
			plat->speed = PLATSPEED * 8;
			plat->low = P_FindLowestFloorSurrounding(sec);

			if (plat->low > sec->floorheight)
				plat->low = sec->floorheight;

			plat->high = sec->floorheight;
			plat->wait = TICRATE*PLATWAIT;
			plat->status = plat_down;
			S_StartSound((mobj_t *)&sec->soundorg,sfx_pstart);
			break;

		case plattype_perpetualRaise:
			plat->speed = PLATSPEED;
			plat->low = P_FindLowestFloorSurrounding(sec);

			if (plat->low > sec->floorheight)
				plat->low = sec->floorheight;

			plat->high = P_FindHighestFloorSurrounding(sec);

			if (plat->high < sec->floorheight)
				plat->high = sec->floorheight;

			plat->wait = TICRATE*PLATWAIT;
			plat->status = (plat_e)(P_Random()&1);

			S_StartSound((mobj_t *)&sec->soundorg,sfx_pstart);
			break;
		}
		P_AddActivePlat(plat);
	}
	return rtn;
}



void P_ActivateInStasis(int tag)
{
	int         i;

	for (i = 0;i < MAXPLATS;i++)
		if (activeplats[i]
			&& (activeplats[i])->tag == tag
			&& (activeplats[i])->status == plat_in_stasis)
		{
			(activeplats[i])->status = (activeplats[i])->oldstatus;
			(activeplats[i])->thinker.function.acp1
			  = (actionf_p1) T_PlatRaise;
		}
}

void EV_StopPlat(line_t* line)
{
	int         j;

	for (j = 0;j < MAXPLATS;j++)
		if (activeplats[j]
			&& ((activeplats[j])->status != plat_in_stasis)
			&& ((activeplats[j])->tag == line->tag))
		{
			(activeplats[j])->oldstatus = (activeplats[j])->status;
			(activeplats[j])->status = plat_in_stasis;
			(activeplats[j])->thinker.function.acv = (actionf_v)NULL;
		}
}

void P_AddActivePlat(plat_t* plat)
{
	int         i;

	for (i = 0;i < MAXPLATS;i++)
		if (activeplats[i] == NULL)
		{
			activeplats[i] = plat;
			return;
		}
	I_Error ("P_AddActivePlat: no more plats!");
}

void P_RemoveActivePlat(plat_t* plat)
{
	int         i;
	for (i = 0;i < MAXPLATS;i++)
		if (plat == activeplats[i])
		{
			(activeplats[i])->sector->specialdata = NULL;
			P_RemoveThinker(&(activeplats[i])->thinker);
			activeplats[i] = NULL;

			return;
		}
	I_Error ("P_RemoveActivePlat: can't find plat!");
}
