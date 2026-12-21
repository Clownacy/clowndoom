#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "syntactic.h"
#include "lexical.h"

void umapinfo_error(const void* const scanner, const UMapInfo* const umapinfo, const UMapInfoState* const state, const char* const message, ...)
{
	va_list args;

	(void)scanner;
	(void)umapinfo;
	(void)state;

	va_start(args, message);
	vfprintf(stderr, message, args);
	va_end(args);
	fputc('\n', stderr);
}

static cc_bool LoadFile(UMapInfo* const map_list, const char* const file_path)
{
	cc_bool success = cc_false;
	FILE* const file = fopen(file_path, "r");

	if (file == NULL)
	{
		fprintf(stderr, "Failed to open file '%s'.\n", file_path);
	}
	else
	{
		yyscan_t flex_state;

	#if UMAPINFO_DEBUG
		umapinfo_debug = 1;
	#endif

		if (umapinfo_lex_init(&flex_state) != 0)
		{
			fputs("'umapinfo_lex_init' failed.\n", stderr);
		}
		else
		{
			/* Parse the source line with Flex and Bison (Lex and Yacc). */
			int parse_result;
			const YY_BUFFER_STATE buffer = umapinfo__create_buffer(file, YY_BUF_SIZE, flex_state);
			UMapInfoState state;
			umapinfo__switch_to_buffer(buffer, flex_state);
			parse_result = umapinfo_parse(flex_state, map_list, &state);
			umapinfo__delete_buffer(buffer, flex_state);

			/* Out of memory. */
			switch (parse_result)
			{
				case 0:
					success = cc_true;
					break;

				case 1:
					fputs("Parse error.\n", stderr);
					break;

				case 2:
					fputs("Out of memory.\n", stderr);
					break;

				default:
					fputs("Unknown error.\n", stderr);
					break;
			}

			if (umapinfo_lex_destroy(flex_state) != 0)
				fputs("'umapinfo_lex_destroy' failed.\n", stderr);
		}

		fclose(file);
	}

	return success;
}

int main(const int argc, char** const argv)
{
	int exit_code = EXIT_FAILURE;
	UMapInfo umapinfo = {0};

	if (argc < 2)
	{
		fputs("Pass file path as first argument.\n", stderr);
	}
	else if (!LoadFile(&umapinfo, argv[1]))
	{
		fprintf(stderr, "Could not read file '%s'.\n", argv[1]);
	}
	else
	{
		unsigned int episode_index;

		for (episode_index = 0; episode_index < umapinfo.total_episodes; ++episode_index)
		{
			Episode* const episode = &umapinfo.episodes[episode_index];
			unsigned int map_index;

			for (map_index = 0; map_index < episode->total_maps; ++map_index)
			{
				MapInfo* const map = &episode->maps[map_index];

				fprintf(stdout, "Name: %.*s\n", (int)String_Length(&map->levelname), String_Data(&map->levelname));
				fprintf(stdout, "Intertext: %.*s\n", (int)String_Length(&map->intertext), String_Data(&map->intertext));
			}
		}

		exit_code = EXIT_SUCCESS;
	}

	return exit_code;
}
