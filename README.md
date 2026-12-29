# ClownDoom

Limit-removing purist Doom port with enhancements and an emphasis on being
lightweight and highly portable. Think 'Crispy Doom minus the bloat'.

## Features

### Enhancements
- HD rendering
- Widescreen
- Configurable field-of-view.
- Assorted bug fixes.
- Better than [CuckyDOOM](https://github.com/cuckydev/CuckyDOOM).

### WAD Compatibility Improvements
- Raised static limits (to [Unity values](https://doomwiki.org/wiki/Static_limits)).
- UMAPINFO support.
- Support for vanilla-incompatible expansions:
  - _Master Levels for Doom II_ (`MASTERLEVELS.WAD`)
  - _No Rest for the Living_ (`NERVE.WAD`)

### Repaired Downgrades
- Features that were broken by the original Linux port:
  - Music support (through WildMIDI).
  - Complete sound effect support (restored missing features such as stopping
    mid-playback and updating positional effects).
  - Low-detail mode.
- Features that were broken by the 1997 source release:
  - Animated Doom 1 intermission screens.
  - Ultimate Doom wall switch textures.
  - Volume levels and volume control.
  - Demo compatibility.

### Portability Improvements
- Addressed various compiler warnings.
- Support for 64-bit CPUs.
- Support for Windows and modern Linux:
  - The X11 code has been converted from 8bpp to 24bpp, which is supported by
    modern X11 servers.
  - The audio code has been migrated from OSS to the miniaudio middleware
    library (supports OSS, ALSA, PulseAudio, JACK, and more).
  - As an alternative to X11 and miniaudio, SDL1, SDL2, and SDL3 backends are
    available.
  - The codebase can be compiled with MSVC.
  - Windows networking code has been added.
- Eliminated reliance on C99 and C extensions, making the codebase pure ANSI C.
- Avoided reliance on implementation-defined order of `P_Random` calls.
- Experimental libretro port.

### New Configuration Options
- `novert` - Disables being able to make the player character walk by moving
  the mouse up and down.
- `always_run` - Makes the player character run instead of walk, and vice
  versa.
- `automap_stats` - Enables kill/item/secret totals in the automap, as well
  as notifications when finding secrets.
- `maximum_messages` - How many messages the HUD can display at once. Goes
  up to 4.
- `aspect_ratio_correction` - Restores the original 4:3 aspect ratio by
  making pixels rectangular.
- `full_colour` - Render with more than 256 colours.
- `prototype_light_amplification_visor_effect` - Restore the 'night vision'
  effect for the light amplification visor from the Press Release Pre-Beta.
- `screen_width` - The screen's horizontal resolution. The maximum is 5040.
- `screen_height` - The screen's vertical resolution. The maximum is 1800.
- `automatic_resolution` - Makes the resolution match the size of the window;
  overrides the above two options.
- `hud_scale` - Multiplies the size of the user interface. 1 renders elements
  at their native resolutions, 2 renders them at double their resolution,
  etc. The maximum value is 9.
- `field_of_view` - The vertical field-of-view.
- `soundfont_preference` - Which style of soundtrack to use. 0 uses wavetable
  synthesis, 1 uses FM synthesis with the GENMIDI lump instruments, and 2
  uses FM synthesis with the custom [DMXOPL3](https://github.com/sneakernets/DMXOPL)
  instruments.

### New Command Line Parameters
- `-iwad`, for loading a specific primary WAD file.
- `-complevel`, supporting options 2, 3, 4, and -1.
  - '-1' fixes various bugs which affect demo-compatibility.
    - Lost Souls not bouncing off of ceilings.
    - [Barons attacking enemies behind them](https://doomwiki.org/wiki/Baron_attacks_a_monster_behind_him).
    - [Broken explosion radius calculation](https://clownacy.wordpress.com/2023/11/29/doom-barrel-explosion-radius-bug/).
    - Not being able to pick up more than one Computer Area Map.
    - The '[blockmap bug](https://doomwiki.org/wiki/Flawed_collision_detection)',
      which causes hit-scan attacks to miss enemies.
- `-full`, for starting in full-screen by default.

## Configuration

Additional settings are found in the configuration file. In POSIX builds, this
file can be found in the user's standard configuration directory
(`XDG_CONFIG_HOME`, or `~/.config/` if it is undefined), named `clowndoomrc`.
In SDL builds, it can be found in the ['pref dir'](https://wiki.libsdl.org/SDL2/SDL_GetPrefPath),
at `clownacy/clowndoom/default.cfg`.

For wavetable synthesis to work, WildMIDI requires a collection of GUS patches.
The patches should come with a Timidity-compatible '.cfg'. file. Set the
`wildmidi_config_path` option in 'clowndoomrc' to the path of this file, and
music should now work. Alternatively, a SoundFont2 ('.sf2') file can be used.
