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

******************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <stdarg.h>

#include "doomdef.h"
#include "m_misc.h"
#include "i_video.h"
#include "i_sound.h"
#include "ib_system.h"

#include "d_net.h"
#include "g_game.h"

#include "i_system.h"




void
I_Tactile
( int   on,
  int   off,
  int   total )
{
  /* UNUSED. */
  (void)on;
  (void)off;
  (void)total;
}

static ticcmd_t emptycmd;
ticcmd_t*       I_BaseTiccmd(void)
{
	return &emptycmd;
}


unsigned char* I_ZoneBase (size_t* size)
{
	/* According to PCDOOM, the DOS version of Doom would use between 1.5MiB and 8MiB of zone memory, depending on what was available. */
	/* Doom Classic raised this to 15MiB. */
	/* Because mobj_t has extra blockmap nodes, and because of 64-bit pointers, we need more memory to handle maps like Punisher 2. */
	static unsigned char buffer[16 * 1024 * 1024];

	*size = sizeof(buffer);
	return buffer;
}



/* I_GetTime */
/* returns time in 1/35th second tics */
int  I_GetTime (void)
{
	return IB_GetTime();
}



/* I_Init */
void I_Init (void)
{
	IB_Init();

	I_StartupSound();
	I_InitGraphics();
}

/* I_Deinit */
void I_Deinit (void)
{
	D_QuitNetGame ();
	I_ShutdownSound();
	M_SaveDefaults ();
	I_ShutdownGraphics();

	IB_Deinit();
}

static cc_bool pending_quit;
static int pending_exit_code;

/* I_Quit */
void I_Quit (int exit_code)
{
	pending_quit = cc_true;
	pending_exit_code = exit_code;
}

cc_bool I_QuitPending(int *exit_code)
{
	if (exit_code != NULL)
		*exit_code = pending_exit_code;

	return pending_quit;
}

void I_WaitFrames(int count)
{
	IB_WaitFrames(count);
}

void I_BeginRead(void)
{
	/* This used to be for drawing the disk icon - see the Hexen source code */
}

void I_EndRead(void)
{
}


/* I_Error */
extern cc_bool demorecording;

void I_ErrorV (const char *error, va_list args)
{
	/* Message first. */
	fputs ("Error: ", stderr);
	vfprintf (stderr, error, args);
	fputc ('\n', stderr);

	fflush( stderr );

	/* Shutdown. Here might be other errors. */
	if (demorecording)
		G_CheckDemoStatus();

	I_Quit(-1);
}

void I_Error (const char *error, ...)
{
	va_list     argptr;

	va_start (argptr,error);
	I_ErrorV (error,argptr);
	va_end (argptr);
}

void I_InfoV (const char *error, va_list args)
{
	vfprintf(stderr, error, args);
	fflush(stderr);
}

void I_Info (const char *error, ...)
{
	va_list     argptr;

	va_start (argptr,error);
	I_InfoV (error,argptr);
	va_end (argptr);
}

void I_Sleep(void)
{
	IB_Sleep();
}

size_t I_GetConfigDirectoryPath(char* const buffer, const size_t size)
{
	return IB_GetConfigDirectoryPath(buffer, size);
}

size_t I_GetSaveDirectoryPath(char* const buffer, const size_t size)
{
	return IB_GetSaveDirectoryPath(buffer, size);
}
