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
        System specific interface stuff.

******************************************************************************/


#ifndef __IB_SYSTEM__
#define __IB_SYSTEM__

#include <stddef.h>

#include "doomtype.h"
#include "ib_file.h"

int  IB_GetTime (void);
void IB_Init (void);
void IB_Deinit (void);
void IB_WaitFrames(int count);
void IB_Sleep(void);
size_t IB_GetConfigDirectoryPath(char *buffer, size_t size);
size_t IB_GetSaveDirectoryPath(char *buffer, size_t size);

#endif
