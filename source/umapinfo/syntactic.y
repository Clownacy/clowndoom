/*
 * Copyright (C) 2022-2026 Clownacy
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/*%define parse.trace*/

%define api.pure

%define api.prefix {umapinfo_}

%param {void *scanner}

%parse-param {UMapInfo *umapinfo}
%parse-param {UMapInfoState *state}

%define parse.error verbose

%code requires {

#include "../clownlibs/clowncommon/clowncommon.h"
#include "string.h"

/* A hack for older versions of Bison. */
/* Should probably be removed when they go out of circulation. */
#if defined(YYBISON) && YYBISON < 30802 && !defined(YYNOMEM)
#define YYNOMEM goto yyexhaustedlab;
#endif

#define YYSTYPE UMAPINFO_STYPE

typedef enum Requirement
{
	REQUIREMENT_ALLOW,
	REQUIREMENT_DISALLOW,
	REQUIREMENT_REQUIRE
} Requirement;

typedef struct Map
{
	unsigned int episode, map;
} Map;

typedef struct BossAction
{
	unsigned int thingtype, linespecial, tag;
} BossAction;

typedef struct BossActionList
{
	BossAction *actions;
	size_t total_actions;
} BossActionList;

typedef struct MapInfo
{
	String levelname, label, author, levelpic;
	Map next, nextsecret;
	String skytexture, music, exitpic, enterpic;
	unsigned int partime;
	cc_bool endgame;
	String endpic;
	cc_bool endbunny;
	String endpalette;
	cc_bool endcast, nointermission;
	String intertext, intertextsecret, interbackdrop, intermusic;
	BossActionList bossactionlist;
	Requirement jumping, crouching, freeaim;
} MapInfo;

typedef struct EpisodeMetadata
{
	String patch, name, key;
} EpisodeMetadata;

typedef struct Episode
{
	MapInfo *maps;
	size_t total_maps;
} Episode;

typedef struct UMapInfo
{
	EpisodeMetadata *episode_metadata;
	size_t total_episode_metadata;
	Episode *episodes;
	size_t total_episodes;
} UMapInfo;

typedef struct UMapInfoState
{
	MapInfo *current_map;
} UMapInfoState;

void DestroyUMapInfo(UMapInfo *umapinfo);

void umapinfo_error(const void *scanner, const UMapInfo *umapinfo, const UMapInfoState *state, const char *message);
CC_ATTRIBUTE_PRINTF(4, 5)
void umapinfo_error_formatted(const void *scanner, const UMapInfo *umapinfo, const UMapInfoState *state, const char *message, ...);

}

%code provides {

}

%code {

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int umapinfo_lex(UMAPINFO_STYPE *yylval_param, void *yyscanner);

static cc_bool ParseMapNameEXMX(Map *map, const char *string)
{
	if (sscanf(string, "E%dM%d", &map->episode, &map->map) != 2)
		return cc_false;

	return cc_true;
}

static cc_bool ParseMapNameMAPXX(Map *map, const char *string)
{
	map->episode = 1;
	if (sscanf(string, "MAP%d", &map->map) != 1)
		return cc_false;

	return cc_true;
}

static cc_bool ParseMapName(Map *map, const char *string)
{
	return ParseMapNameEXMX(map, string) || ParseMapNameMAPXX(map, string);
}

void DestroyUMapInfo(UMapInfo* const umapinfo)
{
	/* It is official - I no longer enjoy programming in C. */
	unsigned int episode_index;

	for (episode_index = 0; episode_index < umapinfo->total_episode_metadata; ++episode_index)
	{
		EpisodeMetadata* const episode_metadata = &umapinfo->episode_metadata[episode_index];

		String_Destroy(&episode_metadata->patch);
		String_Destroy(&episode_metadata->name);
		String_Destroy(&episode_metadata->key);
	}

	free(umapinfo->episode_metadata);

	for (episode_index = 0; episode_index < umapinfo->total_episodes; ++episode_index)
	{
		Episode* const episode = &umapinfo->episodes[episode_index];
		unsigned int map_index;

		for (map_index = 0; map_index < episode->total_maps; ++map_index)
		{
			MapInfo* const map = &episode->maps[map_index];

			String_Destroy(&map->levelname);
			String_Destroy(&map->label);
			String_Destroy(&map->author);
			String_Destroy(&map->levelpic);

			String_Destroy(&map->skytexture);
			String_Destroy(&map->music);
			String_Destroy(&map->exitpic);
			String_Destroy(&map->enterpic);

			String_Destroy(&map->endpic);

			String_Destroy(&map->endpalette);

			String_Destroy(&map->intertext);
			String_Destroy(&map->intertextsecret);
			String_Destroy(&map->interbackdrop);
			String_Destroy(&map->intermusic);

			free(map->bossactionlist.actions);
		}

		free(episode->maps);
	}

	free(umapinfo->episodes);
}

}

%union {
	cc_bool boolean;
	unsigned long unsigned_long;
	String string;
	Requirement requirement;
}

%token TOKEN_MAP
%token TOKEN_CLEAR
%token TOKEN_LEVELNAME
%token TOKEN_LABEL
%token TOKEN_AUTHOR
%token TOKEN_LEVELPIC
%token TOKEN_NEXT
%token TOKEN_NEXTSECRET
%token TOKEN_SKYTEXTURE
%token TOKEN_MUSIC
%token TOKEN_EXITPIC
%token TOKEN_ENTERPIC
%token TOKEN_PARTIME
%token TOKEN_ENDGAME
%token TOKEN_ENDPIC
%token TOKEN_ENDBUNNY
%token TOKEN_ENDPALETTE
%token TOKEN_ENDCAST
%token TOKEN_NOINTERMISSION
%token TOKEN_INTERTEXT
%token TOKEN_INTERTEXTSECRET
%token TOKEN_INTERBACKDROP
%token TOKEN_INTERMUSIC
%token TOKEN_EPISODE
%token TOKEN_BOSSACTION
%token TOKEN_JUMPING
%token TOKEN_CROUCHING
%token TOKEN_FREEAIM
%token<boolean> TOKEN_BOOLEAN
%token<requirement> TOKEN_REQUIREMENT
%token<unsigned_long> TOKEN_NUMBER
%token<unsigned_long> TOKEN_THINGTYPE
%token<string> TOKEN_STRING
%token<string> TOKEN_IDENTIFIER

%type<string> intertext

%start map_info_list

%%

map_info_list
	: map_info
	| map_info_list map_info
	;

map_info
	: map_info_header '{' setting_list '}'
	;

map_info_header
	: TOKEN_MAP TOKEN_IDENTIFIER
	{
		Map map;
		Episode *episode;

		if (!ParseMapName(&map, String_CStr(&$2)))
		{
			umapinfo_error_formatted(scanner, umapinfo, state, "Value '%s' was not a valid 'mapname'", String_CStr(&$2));
			YYERROR;
		}

		if (map.episode >= umapinfo->total_episodes)
		{
			const size_t new_total_episodes = map.episode + 1;
			Episode* const new_episode_list = (Episode*)realloc(umapinfo->episodes, new_total_episodes * sizeof(*umapinfo->episodes));

			if (new_episode_list == NULL)
			{
				YYNOMEM;
			}
			else
			{
				memset(&new_episode_list[umapinfo->total_episodes], 0, (new_total_episodes - umapinfo->total_episodes) * sizeof(*new_episode_list));

				umapinfo->episodes = new_episode_list;
				umapinfo->total_episodes = new_total_episodes;
			}
		}

		episode = &umapinfo->episodes[map.episode];

		if (map.map >= episode->total_maps)
		{
			const size_t new_total_maps = map.map + 1;
			MapInfo* const new_map_list = (MapInfo*)realloc(episode->maps, new_total_maps * sizeof(*episode->maps));

			if (new_map_list == NULL)
			{
				YYNOMEM;
			}
			else
			{
				memset(&new_map_list[episode->total_maps], 0, (new_total_maps - episode->total_maps) * sizeof(*new_map_list));

				episode->maps = new_map_list;
				episode->total_maps = new_total_maps;
			}
		}

		state->current_map = &episode->maps[map.map];

		/* Set the defaults specifically if they are not initialised. */
		if (state->current_map->label.view.buffer == NULL)
			state->current_map->label = $2;

		if (state->current_map->interbackdrop.view.buffer == NULL)
		{
			static const StringView default_interbackdrop = STRING_VIEW_INITIALISER("FLOOR4_8");
			String_CreateCopyView(&state->current_map->interbackdrop, &default_interbackdrop);
		}
	}
	;

intertext
	: TOKEN_STRING
	{
		$$ = $1;
	}
	| intertext ',' TOKEN_STRING
	{
		/* Combine the multiple string arguments into a single string, with newlines inserted between them. */
		const size_t initial_intertext_length = String_Length(&$$);

		if (!String_ResizeNoFill(&$$, initial_intertext_length + 1 + String_Length(&$3)))
			YYNOMEM;

		String_At(&$$, initial_intertext_length) = '\n';

		memcpy(&String_At(&$$, initial_intertext_length + 1), String_Data(&$3), String_Length(&$3));
		String_Destroy(&$3);
	}
	;

junk_setting
	: TOKEN_IDENTIFIER '=' TOKEN_IDENTIFIER
	| junk_setting ',' TOKEN_IDENTIFIER
	| TOKEN_IDENTIFIER '=' TOKEN_CLEAR
	| junk_setting ',' TOKEN_CLEAR
	| TOKEN_IDENTIFIER '=' TOKEN_REQUIREMENT
	| junk_setting ',' TOKEN_REQUIREMENT
	| TOKEN_IDENTIFIER '=' TOKEN_BOOLEAN
	| junk_setting ',' TOKEN_BOOLEAN
	| TOKEN_IDENTIFIER '=' TOKEN_THINGTYPE
	| junk_setting ',' TOKEN_THINGTYPE
	| TOKEN_IDENTIFIER '=' TOKEN_NUMBER
	| junk_setting ',' TOKEN_NUMBER
	| TOKEN_IDENTIFIER '=' TOKEN_STRING
	| junk_setting ',' TOKEN_STRING
	;

setting_list
	: setting
	| setting_list setting
	;

setting
	: TOKEN_LEVELNAME '=' TOKEN_STRING
	{
		state->current_map->levelname = $3;
	}
	| TOKEN_LABEL '=' TOKEN_STRING
	{
		state->current_map->label = $3;
	}
	| TOKEN_LABEL '=' TOKEN_CLEAR
	{
		String_CreateBlank(&state->current_map->label);
	}
	| TOKEN_AUTHOR '=' TOKEN_STRING
	{
		state->current_map->author = $3;
	}
	| TOKEN_LEVELPIC '=' TOKEN_STRING
	{
		state->current_map->levelpic = $3;
	}
	| TOKEN_NEXT '=' TOKEN_STRING
	{
		if (!ParseMapName(&state->current_map->next, String_CStr(&$3)))
		{
			umapinfo_error_formatted(scanner, umapinfo, state, "Value '%s' was not a valid 'mapname'", String_CStr(&$3));
			YYERROR;
		}
	}
	| TOKEN_NEXTSECRET '=' TOKEN_STRING
	{
		if (!ParseMapName(&state->current_map->nextsecret, String_CStr(&$3)))
		{
			umapinfo_error_formatted(scanner, umapinfo, state, "Value '%s' was not a valid 'mapname'", String_CStr(&$3));
			YYERROR;
		}
	}
	| TOKEN_SKYTEXTURE '=' TOKEN_STRING
	{
		state->current_map->skytexture = $3;
	}
	| TOKEN_MUSIC '=' TOKEN_STRING
	{
		state->current_map->music = $3;
	}
	| TOKEN_EXITPIC '=' TOKEN_STRING
	{
		state->current_map->exitpic = $3;
	}
	| TOKEN_ENTERPIC '=' TOKEN_STRING
	{
		state->current_map->enterpic = $3;
	}
	| TOKEN_PARTIME '=' TOKEN_NUMBER
	{
		state->current_map->partime = $3;
	}
	| TOKEN_ENDGAME '=' TOKEN_BOOLEAN
	{
		state->current_map->endgame = $3;
		String_Destroy(&state->current_map->endpic);
		state->current_map->endbunny = cc_false;
		state->current_map->endcast = cc_false;
	}
	| TOKEN_ENDPIC '=' TOKEN_STRING
	{
		state->current_map->endgame = cc_true;
		state->current_map->endpic = $3;
		state->current_map->endbunny = cc_false;
		state->current_map->endcast = cc_false;
	}
	| TOKEN_ENDBUNNY '=' TOKEN_BOOLEAN
	{
		state->current_map->endgame = $3;
		String_Destroy(&state->current_map->endpic);
		state->current_map->endbunny = $3;
		state->current_map->endcast = cc_false;
	}
	| TOKEN_ENDPALETTE '=' TOKEN_STRING
	{
		state->current_map->endpalette = $3;
	}
	| TOKEN_ENDCAST '=' TOKEN_BOOLEAN
	{
		state->current_map->endgame = $3;
		String_Destroy(&state->current_map->endpic);
		state->current_map->endbunny = cc_false;
		state->current_map->endcast = $3;
	}
	| TOKEN_NOINTERMISSION '=' TOKEN_BOOLEAN
	{
		state->current_map->nointermission = $3;
	}
	| TOKEN_INTERTEXT '=' intertext
	{
		state->current_map->intertext = $3;
	}
	| TOKEN_INTERTEXT '=' TOKEN_CLEAR
	{
		String_CreateBlank(&state->current_map->intertext);
	}
	| TOKEN_INTERTEXTSECRET '=' intertext
	{
		state->current_map->intertextsecret = $3;
	}
	| TOKEN_INTERTEXTSECRET '=' TOKEN_CLEAR
	{
		String_CreateBlank(&state->current_map->intertextsecret);
	}
	| TOKEN_INTERBACKDROP '=' TOKEN_STRING
	{
		state->current_map->interbackdrop = $3;
	}
	| TOKEN_INTERMUSIC '=' TOKEN_STRING
	{
		state->current_map->intermusic = $3;
	}
	| TOKEN_EPISODE '=' TOKEN_STRING ',' TOKEN_STRING ',' TOKEN_STRING
	{
		EpisodeMetadata* const new_list = (EpisodeMetadata*)realloc(umapinfo->episode_metadata, ++umapinfo->total_episode_metadata * sizeof(*umapinfo->episode_metadata));

		if (new_list == NULL)
		{
			YYNOMEM;
		}
		else
		{
			EpisodeMetadata* const episode_metadata = &new_list[umapinfo->total_episode_metadata - 1];

			umapinfo->episode_metadata = new_list;

			episode_metadata->patch = $3;
			episode_metadata->name = $5;
			episode_metadata->key = $7; /* Completely undocumented; great specification, fellas! */
		}
	}
	| TOKEN_EPISODE '=' TOKEN_CLEAR
	{
		free(umapinfo->episode_metadata);
		umapinfo->episode_metadata = NULL;
		umapinfo->total_episode_metadata = 0;
	}
	| TOKEN_BOSSACTION '=' TOKEN_THINGTYPE ',' TOKEN_NUMBER ',' TOKEN_NUMBER
	{
		BossActionList* const bossactionlist = &state->current_map->bossactionlist;
		BossAction* const new_list = (BossAction*)realloc(bossactionlist->actions, ++bossactionlist->total_actions * sizeof(*bossactionlist->actions));

		if (new_list == NULL)
		{
			YYNOMEM;
		}
		else
		{
			BossAction* const boss_action = &new_list[bossactionlist->total_actions - 1];

			bossactionlist->actions = new_list;

			boss_action->thingtype = $3;
			boss_action->linespecial = $5;
			boss_action->tag = $7;
		}
	}
	| TOKEN_BOSSACTION '=' TOKEN_CLEAR
	{
		BossActionList* const bossactionlist = &state->current_map->bossactionlist;

		free(bossactionlist->actions);
		bossactionlist->actions = NULL;
		bossactionlist->total_actions = 0;
	}
	| TOKEN_JUMPING '=' TOKEN_REQUIREMENT
	{
		state->current_map->jumping = $3;
	}
	| TOKEN_CROUCHING '=' TOKEN_REQUIREMENT
	{
		state->current_map->crouching = $3;
	}
	| TOKEN_FREEAIM '=' TOKEN_REQUIREMENT
	{
		state->current_map->freeaim = $3;
	}
	| junk_setting
	{
		/* Safely ignore unrecognised settings. */
	}
	;

%%
