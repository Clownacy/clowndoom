#include "m_umapinfo.h"

#include <stdarg.h>
#include <stdlib.h>

#include "i_system.h"
#include "w_wad.h"

UMapInfo umapinfo;

/* TODO: Is there a better way to handle this? */
void umapinfo_error(const void* const scanner, const UMapInfo* const umapinfo, const UMapInfoState* const state, const char* const message, ...)
{
	va_list args;

	(void)scanner;
	(void)umapinfo;
	(void)state;

	va_start(args, message);
	I_Info(message, args);
	va_end(args);
}

void UMapInfo_LoadFromCurrentWAD(void)
{
	/* Apply this WAD's UMAPINFO over the current one. */
	const int lump_number = W_CheckNumForName("UMAPINFO");

	if (lump_number != -1)
	{
		const int lump_size = W_LumpLength(lump_number);
		char *lump_buffer = (char*)malloc(lump_size);

		if (lump_buffer != NULL)
		{
			W_ReadLump(lump_number, lump_buffer);
			if (!UMapInfo_Apply(&umapinfo, lump_buffer, lump_size))
				I_Error("Bad UMAPINFO");
			free(lump_buffer);
		}
	}
}
