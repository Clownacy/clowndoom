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
        DOOM graphics stuff for X11, UNIX.

******************************************************************************/

#ifdef _OPENMP
	#include <omp.h>
#endif

#include <stdlib.h>
#include <string.h>

#include "doomstat.h"
#include "i_system.h"
#include "ib_video.h"
#include "v_video.h"
#include "m_argv.h"
#include "d_main.h"
#include "m_misc.h"
#include "r_main.h"

#include "doomdef.h"

#include "i_video.h"

#define MAX_PALETTES (32*8)

static unsigned char *colors;

static size_t bytes_per_pixel;

static unsigned long *upscale_x_offsets;
static unsigned long *upscale_y_offsets;

static size_t output_width;
static size_t output_height;
static size_t offset_x, offset_y;
static cc_bool passthrough_framebuffer;

#ifdef _OPENMP
static unsigned int framebuffer_render_threads = 1;
#endif


/* I_StartFrame */
void I_StartFrame (void)
{
	/* er? */
}


/* I_StartTic */
void I_StartTic (void)
{
	IB_StartTic();
}


/* I_UpdateNoBlit */
void I_UpdateNoBlit (void)
{
	/* what is this? */
}


/* I_FinishUpdate */
void I_FinishUpdate (void)
{
	static int lasttic;
	int tics;
	unsigned char *pixels;
	size_t pitch;

	colourindex_t* const indexed_pixels = screens[SCREEN_FRAMEBUFFER];

	/* draws little dots on the bottom of the screen */
	if (devparm)
	{
		int i, x, y;

		i = I_GetTime();
		tics = i - lasttic;
		lasttic = i;
		if (tics > 20) tics = 20;

		for (i=0 ; i<tics*2*HUD_SCALE ; i+=2*HUD_SCALE)
			for (x=0 ; x<HUD_SCALE ; ++x)
				for (y=0 ; y<HUD_SCALE ; ++y)
					indexed_pixels[(i+x)*SCREENHEIGHT + SCREENHEIGHT-1-y] = 0xff;
		for ( ; i<20*2*HUD_SCALE ; i+=2*HUD_SCALE)
			for (x=0 ; x<HUD_SCALE ; ++x)
				for (y=0 ; y<HUD_SCALE ; ++y)
					indexed_pixels[(i+x)*SCREENHEIGHT + SCREENHEIGHT-1-y] = 0x0;
	}

	/* Colour, rotate, and scale the screen. */
	IB_GetFramebuffer(&pixels, &pitch);

	pixels += offset_x * bytes_per_pixel;
	pixels += offset_y * pitch;

	#pragma omp parallel num_threads(framebuffer_render_threads) if(framebuffer_render_threads > 1)
	if (passthrough_framebuffer)
	{
		int x;

		#pragma omp for schedule(static)
		for (x = 0; x < SCREENWIDTH; ++x)
		{
		#define PROCESS_LINE(BYTES_PER_PIXEL) \
			do \
			{ \
				typedef struct Pixel \
				{ \
					unsigned char bytes[BYTES_PER_PIXEL]; \
				} Pixel; \
				\
				const Pixel* const pixel_colors = (const Pixel*)colors; \
				const colourindex_t* const source_pointer = &indexed_pixels[x * SCREENHEIGHT]; \
				Pixel* const destination_pointer = (Pixel*)&pixels[x * pitch]; \
				int y; \
				\
				for (y = 0; y < SCREENHEIGHT; ++y) \
					destination_pointer[y] = pixel_colors[source_pointer[y]]; \
			} \
			while (0)

			if (bytes_per_pixel == 4)
				PROCESS_LINE(4);
			else if (bytes_per_pixel == 2)
				PROCESS_LINE(2);

			#undef PROCESS_LINE
		}
	}
	else
	{
		size_t y;

		cc_bool first = cc_true;

		#pragma omp for schedule(static)
		for (y = 0; y < output_height; ++y)
		{
		#define PROCESS_LINE(BYTES_PER_PIXEL) \
			do \
			{ \
				typedef struct Pixel \
				{ \
					unsigned char bytes[BYTES_PER_PIXEL]; \
				} Pixel; \
				\
				const Pixel* const pixel_colors = (const Pixel*)colors; \
				unsigned char* const upscale_line_buffer_pointer = &pixels[y * pitch]; \
				\
				if (first || upscale_y_offsets[y] != upscale_y_offsets[y - 1]) \
				{ \
					size_t x; \
					Pixel* const upscale_line_buffer_pixels = (Pixel*)upscale_line_buffer_pointer; \
					colourindex_t* const indexed_pixels_row = indexed_pixels + upscale_y_offsets[y]; \
					\
					first = cc_false; \
					\
					for (x = 0; x < output_width; ++x) \
						upscale_line_buffer_pixels[x] = pixel_colors[indexed_pixels_row[upscale_x_offsets[x]]]; \
				} \
				else \
				{ \
					memcpy(upscale_line_buffer_pointer, upscale_line_buffer_pointer - pitch, output_width * sizeof(Pixel)); \
				} \
			} while (0)

			if (bytes_per_pixel == 4)
				PROCESS_LINE(4);
			else if (bytes_per_pixel == 2)
				PROCESS_LINE(2);

			#undef PROCESS_LINE
		}
	}

	/* Display the screen. */
	IB_FinishUpdate();
}


/* I_ReadScreen */
void I_ReadScreen (colourindex_t* scr)
{
	memcpy(scr, screens[SCREEN_FRAMEBUFFER], SCREENWIDTH*SCREENHEIGHT*sizeof(colourindex_t));
}


/* I_SetPalette */
void I_SetPalette (palette_t* const palette, const size_t total_palettes)
{
	size_t i;
	const unsigned char* const gamma = gammatable[usegamma];

#ifdef RANGECHECK
	if (total_palettes > MAX_PALETTES)
		I_Error("Bad I_SetPalette");
#endif

	for (i = 0; i < total_palettes; ++i)
	{
		size_t j;

		for (j = 0; j < CC_COUNT_OF(palette[i]); ++j)
		{
			IB_GetColor(&colors[(i * 0x100 + j) * bytes_per_pixel],
				gamma[palette[i][j][0]],
				gamma[palette[i][j][1]],
				gamma[palette[i][j][2]]);
		}
	}
}

static void OutputSizeChanged(const size_t width, const size_t height, const cc_bool aspect_ratio_correction, const cc_bool passthrough_framebuffer_p)
{
	passthrough_framebuffer = passthrough_framebuffer_p;

	if (automatic_resolution)
	{
		output_width = SCREENWIDTH = width;
		output_height = SCREENHEIGHT = height;

		if (aspect_ratio_correction)
			SCREENHEIGHT = height * 5 / 6;

		offset_x = offset_y = 0;

		/* TODO: Deduplicate this with the code in `M_LoadDefaults`. */
		SCREENWIDTH  = CC_CLAMP(ORIGINAL_SCREEN_WIDTH,  MAXIMUM_SCREENWIDTH,  SCREENWIDTH);
		SCREENHEIGHT = CC_CLAMP(ORIGINAL_SCREEN_HEIGHT, MAXIMUM_SCREENHEIGHT, SCREENHEIGHT);
		HUD_SCALE = CC_CLAMP(1, CC_MIN(SCREENWIDTH / ORIGINAL_SCREEN_WIDTH, SCREENHEIGHT / ORIGINAL_SCREEN_HEIGHT), initial_hud_scale);

		R_InitFieldOfView ();
		R_InitLightTables ();

		R_SetViewSize (screenblocks, detailLevel);
	}
	else
	{
		const size_t aspect_ratio_w = SCREENWIDTH;
		const size_t aspect_ratio_h = aspect_ratio_correction ? SCREENHEIGHT * 6 / 5 : SCREENHEIGHT;
		const size_t alternate_width = height * aspect_ratio_w / aspect_ratio_h;
		const size_t alternate_height = width * aspect_ratio_h / aspect_ratio_w;

		if (width >= alternate_width)
		{
			output_width = alternate_width;
			output_height = height;
		}
		else
		{
			output_width = width;
			output_height = alternate_height;
		}

		offset_x = (width - output_width) / 2;
		offset_y = (height - output_height) / 2;
	}

	I_RenderSizeChanged();
}


void I_InitGraphics(void)
{
	IB_InitGraphics("clowndoom", 320 * 4, 240 * 4, &bytes_per_pixel, OutputSizeChanged);

	I_GrabMouse(cc_true);

	/* TODO - handle failed allocations */
	colors = (unsigned char*)malloc(MAX_PALETTES * 0x100 * bytes_per_pixel);
}


void I_ShutdownGraphics(void)
{
	free(colors);

	free(upscale_x_offsets);
	free(upscale_y_offsets);

	IB_ShutdownGraphics();
}


void I_GrabMouse(cc_bool grab)
{
	IB_GrabMouse(grab);
}

void I_ToggleFullscreen(void)
{
	IB_ToggleFullscreen();
}

void I_RenderSizeChanged(void)
{
	size_t i;

	/* Create LUTs for the upscaler */
	free(upscale_x_offsets);
	free(upscale_y_offsets);
	upscale_x_offsets = (unsigned long*)malloc(output_width  * sizeof(unsigned long));
	upscale_y_offsets = (unsigned long*)malloc(output_height * sizeof(unsigned long));

	for (i = 0; i < output_width; ++i)
		upscale_x_offsets[output_width - i - 1] = (i * SCREENWIDTH  / output_width) * SCREENHEIGHT;

	for (i = 0; i < output_height; ++i)
		upscale_y_offsets[i] = i * SCREENHEIGHT / output_height;

#ifdef _OPENMP
	{
		/* Compute how many threads to use. */
		const unsigned int maximum_cores = omp_get_max_threads() / 2; /* Assuming hyper-threading; we want physical cores, not threads. */
		const unsigned int bytes_per_thread = 512 * 1024; /* 512 KiB; arbitrary. */
		const size_t total_framebuffer_bytes = output_width * output_height * bytes_per_pixel;
		framebuffer_render_threads = CC_MIN(maximum_cores, total_framebuffer_bytes / bytes_per_thread);
		I_Info("I_RenderSizeChanged: Using %u framebuffer render threads.\n", framebuffer_render_threads);
	}
#endif
}
