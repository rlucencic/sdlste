# sdlste: the Atari STE on Linux and macOS through SDL 3

esp32ste's STE (`../esp32ste/components/atari_st`, platform independent)
on the sdlemu runtime (`../sdlemu`, its CLAUDE.md: the workflow, the Pi,
the lessons), the 68000 (Musashi, no options) esp32emu's. The machine's own
behaviour, lessons and tests are esp32ste's CLAUDE.md; this project is the
glue.

## Layout

| Path | What |
|---|---|
| `src/main.c` | The STE as an `emu_machine_t`: esp32ste's `main/main.c` through `../sdlemu/tools/port_glue.py` and `port_finish.py`, then by hand: esp32ste's menuconfig defaults as constants (colour monitor, every resolution, GEMDOS host-folder C: drive disabled by default since 2026-12-29, the floppy and ACSI images in its st/), up to 4 MB and the Mega STE's 16 MHz as on the Tab5 (`SETTINGS_16MHZ`), free space by `statvfs()`, the time by `clock_gettime()`, no opcode table copies |
| `src/settings.c` | esp32ste's, over `emu/nvs.h` (section `atari`; defaults an STE, TOS 1.62, 1 MB; the models' TOS and memory lists) |
| `src/tos_rom.c` | `st/roms/tos100.img` ... `tos206.img` through `emu_rom_read()` (the boards map flash partitions of those names; 1.0x's 192 KB at $FC0000) |
| `TODO.md` | The TT and the Falcon (the user's, 2026-12-16): since that day `../sdltt`'s |

Keep `src/` in step with esp32ste's `main/`. Followed to esp32ste
`aa920b5` (2026-12-16): `24847c6`'s Disks row naming the folder drive's
cartridge program, EMUDRIVE.TOS (the web page; checked headless here).
Before: `9834991`, its models (2026-12-16, the user's: "sdlste should look the same"): the Model
row (ST, STE, Mega STE) with the System and Memory rows following it
(`choice_names()`), no CPU row (the Mega STE's 16 MHz is its own), the
model to `st_init()`, the console's `R <model> <tos> <ram KB>`, the ST's
palette on the status page; the setup rows' code the same as esp32ste's
but a comment. Checked headless on the Linux PC (`XDG_CONFIG_HOME` a
scratch folder: the settings file is otherwise the user's): the rows
follow the model, the ST with TOS 1.04 to its desktop at 8 MHz, the Mega
STE with TOS 2.06 at 16 MHz. The next follow starts from `aa920b5`
(`git -C ../esp32ste diff aa920b5 HEAD -- main/`). Before: esp32ste
`eb110c4` (2026-12-02): `c767f19`'s Floppy row (Fast, Auto, Real:
`st_set_floppy_timing()` each frame; an earlier follow had missed it),
`e9e56ed`'s Video row (TOS starts at 50 Hz unless 60 Hz is chosen, the
user's call: European titles), `5ac9c65`'s `.STX` images, `eb110c4`'s
`.MSA` packed again after writes (`st_floppy_flush()` once a floppy's
writes settle). Before: `61d2291` (2026-11-30: `d804ae4`'s open-border
frame shape, 416 x 276 with square pixels, at the window's 600 lines
where the boards take the panel's height; `61d2291`'s CPU clock, a PAL
STE's 32.084988 MHz / 4). To find a missed change, port
esp32ste's `main/` afresh into a scratch folder (`port_glue.py`,
`port_finish.py`) and diff it with `src/`.

## Lessons

- **The opcode table copies are 32-bit sized**: `ST_OPCODE_TABLES_SIZE`
  (0x50000, and the Macs' and the Amiga's) is 0x10000 handler pointers of
  4 bytes plus the cycle counts; on the Pi a pointer is 8 bytes and
  `m68k_use_table_copies()` wrote past the buffer (a crash in `st_init()`).
  The copies are the boards' (tables in faster memory than flash): sdlste
  passes none.
- **The core's sources are a glob** (`CONFIGURE_DEPENDS`): without it a new
  file in esp32ste's core (`acsi.c`) wasn't built until CMake ran again
  (undefined references at the link).

## Build, run, check

```sh
../sdlemu/tools/pi.sh sdlste build
../sdlemu/tools/pi.sh sdlste headless     # or run: the window here
../sdlemu/tools/console.sh i 'm -45 -62 0'
../sdlemu/tools/pi.sh sdlste shot out.png
```

Console: the runtime's (`h`) and esp32ste's: `k <hex>` tap a key by its
scancode, `m <dx> <dy> <btn>` the mouse (a double click: `m 0 0 1`, `m 0 0
0` twice, 40 ms apart), `j <hex>` the joystick in port 1 (held until the
next `j`), `R <model> <tos> <ram KB>` (as esp32ste's), `T <text>` type (`\n` Return; the
keys TOS's own tables give each character, a key every 4 frames). TOS 2.06
takes the first key after its memory test; 1.62 doesn't.

esp32ste's 4040777 (2026-11-29: the STE's fine scroll, raster colours,
line keys, faster blits) followed: the core by itself, `main.c`'s `j` and
`.line_key` (the boards' presenter; the window doesn't use it). Checked
headless: `../esp32ste/tools/scrollboot.py hw` booted, two screenshots
exactly the positions it computes (one grey mapped: sdlemu's lessons).

Checked on the Pi (2026-11-15, headless): TOS 1.62, 1 MB, at 100% to the
GEM desktop; C: opened by a double click (the data folder's folders);
TOS 2.06 with 4 MB to its desktop. By hand (2026-11-16, the window on a
Mac through XQuartz, `pi.sh run`): TOS 2.06, 4 MB, the grabbed mouse
(since sdlemu c4383cf; 7 pictures a second while it moves). ACSI
(2026-11-16, headless): HDDRIVER 13.02's demo image in ACSI 0 (`F 2
/tmp/hddrdemo.img`, then `r`), TOS 2.06 booted through it, C: opened by a
double click showed its files, the data folder's drive was D:. Not yet:
sound heard, floppies, games. The CPU row (8 or 16 MHz) went with
esp32ste's models (2026-12-16): the Mega STE runs at 16 MHz. The Mega ST
(2026-12-24, esp32ste's): settings value 3 (the saved values stay), shown
second on the Model row (`model_order[]`), TOS 1.02 or 1.04, 1, 2 or 4
MB; the Megas' RP5C15 clock in the core. Checked headless: TOS 1.04 to
its desktop at 99%, its Options menu's Blitter ticked, the status row
"Atari Mega ST: a 68000 at 8 MHz, 2 MB RAM, blitter, YM2149, clock";
sdlemu's smoke tests `st`, `tt`, `falcon`, `falcondsp` pass.

The Mega STE's SCC (2026-12-24, esp32ste's `scc.c`; z8530 among the
cores): its lines on TCP ports of 127.0.0.1 as sdltt's, sdlste's own code
in `src/main.c` (not esp32ste's `main/`): Modem 2 (SCC B) 2331, Serial 2
(SCC A) 2332, one client each, listening from the start, passed on only
while the model is the Mega STE. No SLIP (sdltt's `SDLTT_SLIP`). Modem 1
(2026-12-24, the core's MFP USART, every model's now): 2330, as sdltt's,
`st_mfp_tx()`/`st_mfp_receive()`, its DCD and CTS on while a client is
connected (`st_modem1_carrier()` each frame); checked headless, an AUTO
program echoing BIOS device 1 on an STE with TOS 1.62 sent back what a
client wrote on 2330. The SCC, checked headless:
an AUTO program in the data folder echoing BIOS device 7, then 8, gave
back what `nc`-style clients sent on 2331 and on 2332. The Mega STE's SCU
masks (2026-12-24, the core's): the status page's Interrupts row as
esp32ste's `main/main.c` has it, what passes the 68000's mask and the
SCU's ("Mask 3, the SCU's $14 and $60 (VBL, SCC, MFP on)"); checked
headless, the STE's row as before.

The Mega STE's VME LAN card (2026-12-24, esp32ste's `vme.c`; am7990 and
usernet among the cores): `vme_lan` set, the card on esp32emu's usernet
as sdltt's TT (`net_start()`, `net_poll()`: 192.0.2.0/24, follow_guest,
`SDLSTE_FORWARDS=<port>:<the Mega STE's port>[,...]`), started with a
Mega STE, polled while it is one; the status page's Network row as
sdltt's. Checked headless: FreeMiNT 1.18.0's RIEBLSTE.XIF from a floppy
in A: finds it (and FreeMiNT 1.19's 68000 snapshot pings usernet's
gateway through it in esp32ste's host build: its CLAUDE.md) ("RIEBL VME (MSTE) (00:00:36:04:54:54)"), the row "Riebl
VME LAN card 00:00:36:04:54:54 (stopped); NAT 192.0.2.0/24, ...", 101%.
