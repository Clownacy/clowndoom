#include "m_umapinfo.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "doomstat.h"
#include "i_system.h"
#include "w_wad.h"

UMapInfo umapinfo;
MapInfo *current_umapinfo;

static const char umapinfo_doom[] = {
	#include "umapinfo/defaults/Doom.umapinfo.h"
};

static const char umapinfo_doom_french[] = {
	#include "umapinfo/defaults/Doom (French).umapinfo.h"
};

static const char umapinfo_the_ultimate_doom[] = {
	#include "umapinfo/defaults/The Ultimate Doom.umapinfo.h"
};

static const char umapinfo_doom_ii[] = {
	#include "umapinfo/defaults/Doom II.umapinfo.h"
};

static const char umapinfo_doom_ii_french[] = {
	#include "umapinfo/defaults/Doom II (French).umapinfo.h"
};

static const char umapinfo_tnt_evilution[] = {
	#include "umapinfo/defaults/TNT Evilution.umapinfo.h"
};

static const char umapinfo_the_plutonia_experiment[] = {
	#include "umapinfo/defaults/The Plutonia Experiment.umapinfo.h"
};

static const char umapinfo_master_levels_for_doom_ii[] = {
	#include "umapinfo/defaults/Master Levels for Doom II.umapinfo.h"
};

static const char umapinfo_no_rest_for_the_living[] = {
	#include "umapinfo/defaults/No Rest for the Living.umapinfo.h"
};

/* TODO: Is there a better way to handle this? */
void umapinfo_error(const void* const scanner, const UMapInfo* const umapinfo, const UMapInfoState* const state, const char* const message)
{
	umapinfo_error_formatted(scanner, umapinfo, state, "%s", message);
}

void umapinfo_error_formatted(const void* const scanner, const UMapInfo* const umapinfo, const UMapInfoState* const state, const char* const message, ...)
{
	va_list args;

	(void)scanner;
	(void)umapinfo;
	(void)state;

	va_start(args, message);
	I_Info(message, args);
	va_end(args);
}

static void ApplyUMapInfo(const char* const data, const size_t size)
{
	if (!UMapInfo_Apply(&umapinfo, data, size))
		I_Error("Bad UMAPINFO");
}

void UMapInfo_LoadDefault(void)
{
	memset(&umapinfo, 0, sizeof(umapinfo));

	switch ( gamemission )
	{
		default:
		case none:
			/* Uh oh. */
		case doom:
			ApplyUMapInfo(umapinfo_doom, CC_COUNT_OF(umapinfo_doom));
			if (language == french)
				ApplyUMapInfo(umapinfo_doom_french, CC_COUNT_OF(umapinfo_doom_french));
			if (gamemode == retail)
				ApplyUMapInfo(umapinfo_the_ultimate_doom, CC_COUNT_OF(umapinfo_the_ultimate_doom));
			break;

		case doom2:
			ApplyUMapInfo(umapinfo_doom_ii, CC_COUNT_OF(umapinfo_doom_ii));
			if (language == french)
				ApplyUMapInfo(umapinfo_doom_ii_french, CC_COUNT_OF(umapinfo_doom_ii_french));
			break;

		case pack_plut:
			ApplyUMapInfo(umapinfo_the_plutonia_experiment, CC_COUNT_OF(umapinfo_the_plutonia_experiment));
			break;

		case pack_tnt:
			ApplyUMapInfo(umapinfo_tnt_evilution, CC_COUNT_OF(umapinfo_tnt_evilution));
			break;

		case pack_master:
			ApplyUMapInfo(umapinfo_doom_ii, CC_COUNT_OF(umapinfo_doom_ii));
			ApplyUMapInfo(umapinfo_master_levels_for_doom_ii, CC_COUNT_OF(umapinfo_master_levels_for_doom_ii));
			break;

		case pack_nerve:
			ApplyUMapInfo(umapinfo_doom_ii, CC_COUNT_OF(umapinfo_doom_ii));
			ApplyUMapInfo(umapinfo_no_rest_for_the_living, CC_COUNT_OF(umapinfo_no_rest_for_the_living));
			break;
	}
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
			ApplyUMapInfo(lump_buffer, lump_size);
			free(lump_buffer);
		}
	}
}

void UMapInfo_UpdateCurrentMap(void)
{
	current_umapinfo = &umapinfo.episodes[gameepisode].maps[gamemap];
}
