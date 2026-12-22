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

   DESCRIPTION:  Heads-up displays

******************************************************************************/

#include "doomdef.h"
#include "doomstat.h"

#include "z_zone.h"

#include "m_swap.h"

#include "am_map.h"
#include "hu_stuff.h"
#include "hu_lib.h"
#include "m_misc.h"
#include "m_umapinfo.h"
#include "w_wad.h"
#include "v_video.h"

#include "s_sound.h"
#include "st_stuff.h"

#include "doomstat.h"

/* Data. */
#include "dstrings.h"
#include "sounds.h"

/* Locally used constants, shortcuts. */
#define HU_YSPACING     HU_FONTYSPACING(hu_font)
#define HU_TITLEHEIGHT  1
#define HU_TITLEX       0
#define HU_TITLEY       (SCREENHEIGHT - ST_HEIGHT - HU_YSPACING)
#define HU_TOTALSX      (SCREENWIDTH - 6 * 8 * HUD_SCALE)
#define HU_TOTALSY      (SCREENHEIGHT - ST_HEIGHT - HU_YSPACING * 3)

#define HU_MSGWIDTH     64      /* in characters */
#define HU_MSGHEIGHT    maximum_messages

#define HU_INPUTTOGGLE  't'
#define HU_INPUTX       HU_MSGX
#define HU_INPUTY       (HU_MSGY + (HU_MSGHEIGHT * HU_YSPACING))
#define HU_INPUTWIDTH   64
#define HU_INPUTHEIGHT  1



const char* const       player_names[] =
{
	HUSTR_PLRGREEN,
	HUSTR_PLRINDIGO,
	HUSTR_PLRBROWN,
	HUSTR_PLRRED
};


static player_t*        plr;
patch_t*                hu_font[HU_FONTSIZE];
static hu_textline_t    w_title;
cc_bool                 chat_on;
static hu_itext_t       w_chat;
static cc_bool          always_off = cc_false;
static char             chat_dest[MAXPLAYERS];
static hu_itext_t w_inputbuffer[MAXPLAYERS];

static cc_bool          message_on;
cc_bool                 message_dontfuckwithme;
static cc_bool          message_nottobefuckedwith;

static hu_stext_t       w_message;
static int              message_counter;

static cc_bool          headsupactive = cc_false;


static const char*     shiftxform;

static const char french_shiftxform[] =
{
	0,
	1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
	11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
	21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
	31,
	' ', '!', '"', '#', '$', '%', '&',
	'"', /* shift-' */
	'(', ')', '*', '+',
	'?', /* shift-, */
	'_', /* shift-- */
	'>', /* shift-. */
	'?', /* shift-/ */
	'0', /* shift-0 */
	'1', /* shift-1 */
	'2', /* shift-2 */
	'3', /* shift-3 */
	'4', /* shift-4 */
	'5', /* shift-5 */
	'6', /* shift-6 */
	'7', /* shift-7 */
	'8', /* shift-8 */
	'9', /* shift-9 */
	'/',
	'.', /* shift-; */
	'<',
	'+', /* shift-= */
	'>', '?', '@',
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
	'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
	'[', /* shift-[ */
	'\\', /* shift-backslash */
	']', /* shift-] */
	'"', '_',
	'\'', /* shift-` */
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
	'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
	'{', '|', '}', '~', 127

};

static const char english_shiftxform[] =
{

	0,
	1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
	11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
	21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
	31,
	' ', '!', '"', '#', '$', '%', '&',
	'"', /* shift-' */
	'(', ')', '*', '+',
	'<', /* shift-, */
	'_', /* shift-- */
	'>', /* shift-. */
	'?', /* shift-/ */
	')', /* shift-0 */
	'!', /* shift-1 */
	'@', /* shift-2 */
	'#', /* shift-3 */
	'$', /* shift-4 */
	'%', /* shift-5 */
	'^', /* shift-6 */
	'&', /* shift-7 */
	'*', /* shift-8 */
	'(', /* shift-9 */
	':',
	':', /* shift-; */
	'<',
	'+', /* shift-= */
	'>', '?', '@',
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
	'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
	'[', /* shift-[ */
	'\\', /* shift-backslash */
	']', /* shift-] */
	'"', '_',
	'\'', /* shift-` */
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N',
	'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
	'{', '|', '}', '~', 127
};

static const char frenchKeyMap[128]=
{
	0,
	1,2,3,4,5,6,7,8,9,10,
	11,12,13,14,15,16,17,18,19,20,
	21,22,23,24,25,26,27,28,29,30,
	31,
	' ','!','"','#','$','%','&','%','(',')','*','+',';','-',':','!',
	'0','1','2','3','4','5','6','7','8','9',':','M','<','=','>','?',
	'@','Q','B','C','D','E','F','G','H','I','J','K','L',',','N','O',
	'P','A','R','S','T','U','V','Z','X','Y','W','^','\\','$','^','_',
	'@','Q','B','C','D','E','F','G','H','I','J','K','L',',','N','O',
	'P','A','R','S','T','U','V','Z','X','Y','W','^','\\','$','^',127
};

static char ForeignTranslation(unsigned char ch)
{
	return ch < 128 ? frenchKeyMap[ch] : ch;
}

void HU_Init(void)
{

	int         i;
	char        buffer[9];

	if (language == french)
		shiftxform = french_shiftxform;
	else
		shiftxform = english_shiftxform;

	/* load the heads-up font */
	for (i=0;i<HU_FONTSIZE;i++)
	{
		sprintf(buffer, "STCFN%.3u", HU_FONTSTART + i);
		hu_font[i] = (patch_t *) W_CacheLumpName(buffer, PU_STATIC);
	}

}

void HU_Stop(void)
{
	headsupactive = cc_false;
}

void HU_Start(void)
{
	int         i;

	if (headsupactive)
		HU_Stop();

	plr = &players[consoleplayer];
	message_on = cc_false;
	message_dontfuckwithme = cc_false;
	message_nottobefuckedwith = cc_false;
	chat_on = cc_false;

	/* create the message widget */
	HUlib_initSText(&w_message,
					HU_MSGX, HU_MSGY, HU_MSGHEIGHT,
					hu_font,
					HU_FONTSTART, &message_on);

	/* create the map title widget */
	HUlib_initTextLine(&w_title,
					   HU_TITLEX, HU_TITLEY,
					   hu_font,
					   HU_FONTSTART);

	if (!String_Empty(&current_umapinfo->label))
	{
		HUlib_addStringToTextLine(&w_title, String_Data(&current_umapinfo->label), String_Length(&current_umapinfo->label));
		HUlib_addStringToTextLine(&w_title, ": ", 2);
	}
	HUlib_addStringToTextLine(&w_title, String_Data(&current_umapinfo->levelname), String_Length(&current_umapinfo->levelname));

	/* create the chat widget */
	HUlib_initIText(&w_chat,
					HU_INPUTX, HU_INPUTY,
					hu_font,
					HU_FONTSTART, &chat_on);

	/* create the inputbuffer widgets */
	for (i=0 ; i<MAXPLAYERS ; i++)
		HUlib_initIText(&w_inputbuffer[i], 0, 0, 0, 0, &always_off);

	headsupactive = cc_true;
}

static void
DrawMonospaceText
( int         x,
  int         y,
  const char* s )
{

	int                 i;
	int                 w;
	unsigned char       c;

	for (i=0;s[i]!='\0'; i++)
	{
		w = 8 * HUD_SCALE;
		if (x + w > SCREENWIDTH)
			break;

		c = M_toupper(s[i]);
		if (c != ' '
			&& c >= HU_FONTSTART
			&& c <= '_')
		{
			const patch_t* const patch = hu_font[c - HU_FONTSTART];
			V_DrawPatch(x + (8 - patch->width) / 2 * HUD_SCALE, y, SCREEN_FRAMEBUFFER, patch);
		}

		x += w;
	}
}

static void DoTotal(const char letter, const int y, const int current, const int max)
{
	char buffer[3 + 3 + 1];
	sprintf(buffer, "%3d%% %c", max == 0 ? 100 : 100 * current / max, letter);
	DrawMonospaceText(HU_TOTALSX, y, buffer);
}

void HU_Drawer(void)
{

	HUlib_drawSText(&w_message);
	HUlib_drawIText(&w_chat);
	if (automapactive)
	{
		HUlib_positionTextLine(&w_title, HU_TITLEX, HU_TITLEY);
		HUlib_drawTextLine(&w_title, cc_false);

		if (deathmatch == DM_OFF && automap_stats)
		{
			int i, kills, items, secrets;

			kills = items = secrets = 0;

			for (i = 0; i < MAXPLAYERS; ++i)
			{
				kills += players[i].killcount;
				items += players[i].itemcount;
				secrets += players[i].secretcount;
			}

			DoTotal('K', HU_TOTALSY + HU_YSPACING * 0, kills, totalkills);
			DoTotal('I', HU_TOTALSY + HU_YSPACING * 1, items, totalitems);
			DoTotal('S', HU_TOTALSY + HU_YSPACING * 2, secrets, totalsecret);
		}
	}

}

void HU_Erase(void)
{

	HUlib_eraseSText(&w_message);
	HUlib_eraseIText(&w_chat);
	HUlib_eraseTextLine(&w_title);

}

void HU_Ticker(void)
{

	int i, rc;
	char c;

	/* tick down message counter if message is up */
	if (message_counter && !--message_counter)
	{
		message_on = cc_false;
		message_nottobefuckedwith = cc_false;
	}

	if (showMessages || message_dontfuckwithme)
	{

		/* display message if necessary */
		if ((plr->message && !message_nottobefuckedwith)
			|| (plr->message && message_dontfuckwithme))
		{
			HUlib_addMessageToSText(&w_message, NULL, plr->message);
			plr->message = NULL;
			message_on = cc_true;
			message_counter = HU_MSGTIMEOUT;
			message_nottobefuckedwith = message_dontfuckwithme;
			message_dontfuckwithme = cc_false;
		}

	} /* else message_on = false; */

	/* check for incoming chat characters */
	if (netgame)
	{
		for (i=0 ; i<MAXPLAYERS; i++)
		{
			if (!playeringame[i])
				continue;
			if (i != consoleplayer
				&& (c = players[i].cmd.chatchar))
			{
				if (c <= HU_BROADCAST)
					chat_dest[i] = c;
				else
				{
					if (c >= 'a' && c <= 'z')
						c = (char) shiftxform[(unsigned char) c];
					rc = HUlib_keyInIText(&w_inputbuffer[i], c);
					if (rc && c == KEY_ENTER)
					{
						if (w_inputbuffer[i].l.len
							&& (chat_dest[i] == consoleplayer+1
								|| chat_dest[i] == HU_BROADCAST))
						{
							HUlib_addMessageToSText(&w_message,
													player_names[i],
													w_inputbuffer[i].l.l);

							message_nottobefuckedwith = cc_true;
							message_on = cc_true;
							message_counter = HU_MSGTIMEOUT;
							if ( gamemode == commercial )
							  S_StartSound(NULL, sfx_radio);
							else
							  S_StartSound(NULL, sfx_tink);
						}
						HUlib_resetIText(&w_inputbuffer[i]);
					}
				}
				players[i].cmd.chatchar = 0;
			}
		}
	}

}

#define QUEUESIZE               128

static char     chatchars[QUEUESIZE];
static int      head = 0;
static int      tail = 0;


void HU_queueChatChar(char c)
{
	if (((head + 1) & (QUEUESIZE-1)) == tail)
	{
		plr->message = HUSTR_MSGU;
	}
	else
	{
		chatchars[head] = c;
		head = (head + 1) & (QUEUESIZE-1);
	}
}

char HU_dequeueChatChar(void)
{
	char c;

	if (head != tail)
	{
		c = chatchars[tail];
		tail = (tail + 1) & (QUEUESIZE-1);
	}
	else
	{
		c = 0;
	}

	return c;
}

cc_bool HU_Responder(const event_t *ev)
{

	static char         lastmessage[HU_MAXLINELENGTH+1];
	const char*         macromessage;
	cc_bool             eatkey = cc_false;
	static cc_bool      shiftdown = cc_false;
	static cc_bool      altdown = cc_false;
	unsigned char       c;
	int                 i;
	int                 numplayers;

	static const char           destination_keys[MAXPLAYERS] =
	{
		HUSTR_KEYGREEN,
		HUSTR_KEYINDIGO,
		HUSTR_KEYBROWN,
		HUSTR_KEYRED
	};

	static int          num_nobrainers = 0;

	numplayers = 0;
	for (i=0 ; i<MAXPLAYERS ; i++)
		numplayers += playeringame[i];

	if (ev->data1 == KEY_RSHIFT)
	{
		shiftdown = ev->type == ev_keydown;
		return cc_false;
	}
	else if (ev->data1 == KEY_RALT || ev->data1 == KEY_LALT)
	{
		altdown = ev->type == ev_keydown;
		return cc_false;
	}

	if (ev->type != ev_keydown)
		return cc_false;

	if (!chat_on)
	{
		if (ev->data1 == HU_MSGREFRESH)
		{
			message_on = cc_true;
			message_counter = HU_MSGTIMEOUT;
			eatkey = cc_true;
		}
		else if (netgame && ev->data1 == HU_INPUTTOGGLE)
		{
			eatkey = chat_on = cc_true;
			HUlib_resetIText(&w_chat);
			HU_queueChatChar(HU_BROADCAST);
		}
		else if (netgame && numplayers > 2)
		{
			for (i=0; i<MAXPLAYERS ; i++)
			{
				if (ev->data1 == destination_keys[i])
				{
					if (playeringame[i] && i!=consoleplayer)
					{
						eatkey = chat_on = cc_true;
						HUlib_resetIText(&w_chat);
						HU_queueChatChar(i+1);
						break;
					}
					else if (i == consoleplayer)
					{
						num_nobrainers++;
						if (num_nobrainers < 3)
							plr->message = HUSTR_TALKTOSELF1;
						else if (num_nobrainers < 6)
							plr->message = HUSTR_TALKTOSELF2;
						else if (num_nobrainers < 9)
							plr->message = HUSTR_TALKTOSELF3;
						else if (num_nobrainers < 32)
							plr->message = HUSTR_TALKTOSELF4;
						else
							plr->message = HUSTR_TALKTOSELF5;
					}
				}
			}
		}
	}
	else
	{
		c = ev->data1;
		/* send a macro */
		if (altdown)
		{
			c = c - '0';
			if (c > 9)
				return cc_false;
			/* I_Info("got here\n"); */
			macromessage = chat_macros[c];

			/* kill last message with a '\n' */
			HU_queueChatChar(KEY_ENTER); /* DEBUG!!! */

			/* send the macro message */
			while (*macromessage)
				HU_queueChatChar(*macromessage++);
			HU_queueChatChar(KEY_ENTER);

			/* leave chat mode and notify that it was sent */
			chat_on = cc_false;
			strcpy(lastmessage, chat_macros[c]);
			plr->message = lastmessage;
			eatkey = cc_true;
		}
		else
		{
			if (language == french)
				c = ForeignTranslation(c);
			if (shiftdown || (c >= 'a' && c <= 'z'))
				c = shiftxform[c];
			eatkey = HUlib_keyInIText(&w_chat, c);
			if (eatkey)
			{
				/*static unsigned char buf[20];*/ /* DEBUG */
				HU_queueChatChar(c);

				/* sprintf(buf, "KEY: %d => %d", ev->data1, c); */
				/*      plr->message = buf; */
			}
			if (c == KEY_ENTER)
			{
				chat_on = cc_false;
				if (w_chat.l.len)
				{
					strcpy(lastmessage, w_chat.l.l);
					plr->message = lastmessage;
				}
			}
			else if (c == KEY_ESCAPE)
				chat_on = cc_false;
		}
	}

	return eatkey;

}
