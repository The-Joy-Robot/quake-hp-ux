# Quake for HP-UX

*[Leer en español](LEEME.md)*

A port of Quake 1.09 (id Software GPL source) to an HP Visualize B2000 workstation running HP-UX 11.00.

![Quake running on the HP Visualize B2000](quake-hp-ux-demo.jpg)

[![Watch the video](https://img.youtube.com/vi/6L7tLV-bWwU/0.jpg)](https://www.youtube.com/watch?v=6L7tLV-bWwU)

## Test machine

| | |
|---|---|
| Machine | HP Visualize B2000 |
| CPU | PA-RISC (big-endian) |
| OS | HP-UX B.11.00 |
| Compiler | HP C compiler (`cc -Ae +O2`) |
| Graphics | X11 with MIT-SHM |
| Sound | Built-in audio, `/dev/audio` |

## Changes

### `src/Makefile.hpux`
Based on the Solaris Makefile, because Solaris is also a big-endian RISC UNIX and already builds without x86 assembly.
- GNU make syntax removed and architecture detection disabled.
- `gcc` replaced by the HP C compiler (`cc -Ae`, `+O2` for release).
- X11 libraries taken from `/usr/lib/X11R6`.
- Sun files replaced: `sys_sun` by `sys_hpux`, `vid_sunx` by the generic `vid_x`, and `snd_sun` by `snd_hpux` together with `snd_dma`, `snd_mix` and `snd_mem`.

### `src/sys_hpux.c`
A copy of `sys_linux.c`, which supports `-mem`, `-basedir` and `-nostdout` and restores the terminal on exit.
- `FNDELAY` does not exist on HP-UX, so it was replaced by the POSIX constant `O_NDELAY` (4 lines).

### `src/snd_hpux.c`
A copy of `snd_sun.c` with the minimum changes. The original Sun lines are kept as `/* SUN: */` comments and the new lines are marked `// HP-UX`.
- Header `sys/audioio.h` replaced by `sys/audio.h`.
- The Sun `audio_info_t` structure replaced by the HP-UX `struct audio_status`.
- One `ioctl` per setting (16 bit format, 11025 Hz, channels) instead of a single `AUDIO_SETINFO`.
- `AUDIO_SET_OUTPUT` added, because the audio output is set to "none" after every boot.
- New `written` counter. Sun reports the samples already played, but HP-UX only reports the bytes still waiting in the queue, so played = written - pending.
- The `writebuf` in `SNDDMA_Submit` was enlarged from 1024 bytes to `BUFFER_SIZE` (8 KB), so the sound card never runs out of data.
- `written` only adds the bytes that `write` really accepted, so the counter never gets ahead of the real playback.

### `src/snd_dma.c`
One line: `__hpux` was added to the Sun condition, so the game uses `SNDDMA_GetSamples` (total samples played) instead of counting the laps of the circular buffer.

### `tool/tone.c`
A small test program that plays a 4 second square wave beep on `/dev/audio`, used to learn the HP-UX audio API before touching Quake.

## Build

On the HP-UX machine:

```sh
cd src
make -f Makefile.hpux build_release
```

The binary is created as `src/release/quake.sw`.

To build the tone test:

```sh
cd tool
cc -Ae -o tone tone.c
./tone
```

## Run

Quake looks for the game data in an `id1` folder (lowercase) next to the binary. Copy `shareware/ID1` there as `id1`, with `pak0.pak` in lowercase too.

```sh
./quake.sw
./quake.sw -winsize 640 480 -mem 16
```

Useful options:

| Option | Description |
|---|---|
| `-winsize <w> <h>` | Window size, up to 1280x1024 (default 320x200) |
| `-mem <MB>` | Memory for the game (default 8 MB), needed for bigger windows |
| `-nosound` | Start without sound |

Useful console commands (open the console with `~`):

| Command | Description |
|---|---|
| `_windowed_mouse 1` | Keep the mouse inside the window |
| `+mlook` | Look up and down with the mouse |
| `timedemo demo1` | Benchmark, prints the frames per second |

If HP Aserver is playing a sound, `/dev/audio` is busy and Quake starts without sound.

## License

Quake source code is released by id Software under the GNU General Public License v2.

## Contact

**Jonathan Pablo Toledo Moya**
info@thejoyrobot.com