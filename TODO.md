# sdlste: to do

## The TT and the Falcon (the user's request, 2026-12-16)

Moved to `../sdltt` the same day (the user's call: one emulator of their
own for the TT and the Falcon, a 68030 build; the machine in esp32ste's
core behind `ST_TT`). Its TODO.md carries this plan on; kept here as it was.

sdlste gets the Model row with esp32ste (ST, STE, Mega STE; the System
row follows the model) and should also have an **Atari TT** and an
**Atari Falcon**. The boards may never run them (a 68030 at 32 or 16 MHz,
up to 14 MB of RAM): this is the desktop version's.

**The ROMs** (TOSEC's "Atari ST - Operating Systems - [IMG]" set on the
user's Drive, Development/Emulators/ATARI_ST_STE_TT; unpacked into
`~/Development/ste-dl/2026-12-16/tos/`, not in git):

| Machine | TOS | Images |
|---|---|---|
| TT | 3.06 (1991) | German, UK: 512 KB at $E00000. No US image in the set |
| Falcon | 4.00 (1992), 4.02, 4.04 (1993) | multi-language (country 127), 512 KB at $E00000. 4.00's image is a byte short (524,287): 4.02 and 4.04 |

The set also has EmuTOS builds for the Falcon.

**What each needs** (esp32ste's core is an STE: a 68000, ST RAM to
4 MB, the STE's shifter, ACSI):

- Both: a 68030 (esp32emu's Musashi has it, with the 68030's MMU: its
  patch `0008`; the Macs' and the Amiga's 68EC020 run on it), RAM past
  4 MB (TT-RAM / the Falcon's 14 MB ST RAM), the caches' control (CACR),
  TOS 3/4's cookies.
- The TT: the TT shifter (TT Low/Medium/High, its 256-colour palette),
  a second MFP, the SCC, the RTC (MC146818), SCSI (NCR 5380), the VME bus,
  the TT's DMA sound (the STE's).
- The Falcon: the Videl (its modes, 16-bit true colour), the DSP56001
  (esp32emu's `dsp56k`, the SGI Indigo's: its CLAUDE.md names the Falcon
  as a later user), the Falcon's sound matrix and CODEC, IDE, SCSI, the
  RTC.

In esp32ste's core (`../esp32ste/components/atari_st`, shared) as new
`st_model_t` values, so the boards could take them up later, or in
sdlste only if they don't fit the core's frame loop.

## Roadmap (2026-12-30)

- [x] Add MIDI over TCP (as in `sdltt`). (Done 2026-12-30: enabled MIDI ACIA tx/rx on desktop `esp32ste` builds and wired TCP port 2334 in `sdlste/src/main.c`.)
- [x] Add FPU option for Mega STE. (Done 2026-12-30: SFP-004 memory-mapped MC68881/68882 FPU at `$FFFA40-$FFFA5F` in `esp32ste/io.c` and `FPU` None/68881/68882 setup choice in `sdlste`.)
- [x] Add optional setup toggle (off by default) for the GEMDOS host-folder drive. (Done 2026-12-30: `Folder C:` choice row Off/On in `sdlste`, persisted as `folder` in NVS, default Off.)
