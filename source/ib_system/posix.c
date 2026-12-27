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
#include <sys/time.h>
#include <unistd.h>

#include "../doomdef.h"

#include "../d_main.h"

#include "../ib_system.h"

int main(int argc, char **argv)
{
	int exit_code;
	D_DoomInit(argc, argv);
	while (!D_DoomQuitPending(&exit_code))
		D_DoomLoop();
	D_DoomDeinit();
	return exit_code;
}

/* IB_GetTime */
/* returns time in 1/35th second tics */
int  IB_GetTime (void)
{
	struct timeval      tp;
	struct timezone     tzp;
	int                 newtics;
	static int          basetime=0;

	gettimeofday(&tp, &tzp);
	if (!basetime)
		basetime = tp.tv_sec;
	newtics = (tp.tv_sec-basetime)*TICRATE + tp.tv_usec*TICRATE/1000000;
	return newtics;
}


/* IB_Init */
void IB_Init (void)
{
}


/* IB_Deinit */
void IB_Deinit (void)
{
}


void IB_WaitFrames(int count)
{
#ifdef SGI
	sginap(1);
#else
#ifdef SUN
	sleep(0);
#else
	usleep (count * (1000000/TICRATE) );
#endif
#endif
}


void IB_Sleep(void)
{
	usleep(1);
}


static size_t IB_GetDirectoryCommon(char* const buffer, const size_t size)
{
	static const struct
	{
		const char* environment_variable_name;
		const char* path_suffix;
	} directories = {
		{"XDG_CONFIG_HOME", "/"},
		{"HOME", "/.config/"},
	};

	size_t i, offset;

	if (size != 0)
		buffer[0] = '\0';

	for (i = 0; i < CC_COUNT_OF(directories); ++i)
	{
		const char* const configdir = getenv(directories[i].environment_variable_name);

		if (configdir != NULL)
		{
			offset = M_StringCopy(buffer, size, configdir);
			offset += M_StringCopyOffset(buffer, size, offset, directories[i].path_suffix);
			break;
		}
	}

	offset += M_StringCopyOffset(buffer, size, offset, "clownacy/clowndoom/");

	mkdir(buffer, 0755);

	return offset;
}

size_t IB_GetConfigDirectoryPath(char* const buffer, const size_t size)
{
	return IB_GetDirectoryCommon(buffer, size);
}

size_t IB_GetSaveDirectoryPath(char *buffer, size_t size)
{
	return IB_GetDirectoryCommon(buffer, size);
}
