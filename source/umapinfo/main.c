#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "umapinfo.h"

typedef struct FileBuffer
{
	char *buffer;
	size_t size;
} FileBuffer;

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
	vfprintf(stderr, message, args);
	va_end(args);
	fputc('\n', stderr);
}

static cc_bool FileBuffer_Create(FileBuffer* const file_buffer, const char* const file_path)
{
	FILE* const file = fopen(file_path, "rb");

	if (file != NULL)
	{
		fseek(file, 0, SEEK_END);
		file_buffer->size = ftell(file);

		if (file_buffer->size != (size_t)-1)
		{
			rewind(file);

			file_buffer->buffer = (char*)malloc(file_buffer->size);

			if (file_buffer->buffer != NULL)
			{
				if (fread(file_buffer->buffer, 1, file_buffer->size, file) == file_buffer->size)
				{
					fclose(file);
					return cc_true;
				}

				free(file_buffer->buffer);
			}
		}

		fclose(file);
	}

	return cc_false;
}

static void FileBuffer_Destroy(FileBuffer* const file_buffer)
{
	free(file_buffer->buffer);
}

static cc_bool LoadFile(UMapInfo* const umapinfo, const char* const file_path)
{
	FileBuffer file;

	if (!FileBuffer_Create(&file, file_path))
	{
		fprintf(stderr, "Failed to open file '%s'.\n", file_path);
		return cc_false;
	}

	UMapInfo_Apply(umapinfo, file.buffer, file.size);
	FileBuffer_Destroy(&file);
	return cc_true;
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
