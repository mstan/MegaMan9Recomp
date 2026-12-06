# Mega Man 9 Recomp

A separate desktop launcher for Mega Man 9 (USA), with optional DLC import,
adaptive display settings and game-specific mods.

## Highlights

- A dedicated game launcher with game and optional DLC import.
- Adaptive **Fit to screen**, with layouts for the intro, menus and gameplay.
- Optional Mega Man/Proto Man switching with the matching DLC, plus quick
  switching between acquired weapons.
- Persistent controller/display settings, original native progress and a
  stable window when opening and resuming settings.

![Mega Man 9 stage selection with its adaptive widescreen presentation](docs/images/mega-man-9-running.png)

*Stage selection using the adaptive presentation. Bitmap artwork keeps its
original detail.*

## First launch

Extract the complete package and open **Mega Man 9**. On Home, select your own
**Wii common key** (a 16-byte file or 32 hexadecimal digits), then **Import game
WAD** with your original USA game WAD. Press **Play**. The package contains
compiled game code; it validates and imports your data automatically. The
default route needs no NAND backup, BootMii `keys.bin`, BIOS or build tools.

Use **Add DLC** for the optional matching DLC WAD. It contains additional
character, stage and difficulty resources, so the base game does not unlock it
without that WAD. Imports preserve original tickets and metadata and verify
decrypted content hashes. Unsupported boot revisions are rejected. No game,
DLC, key, NAND or DSP firmware is included.

**Advanced: original system data** retains the full-system alternative. Import
your supported Wii Menu 4.3U backup or extracted NAND containing the game.
An encrypted backup needs its matching console keys beside `nand.bin` or in
its BootMii footer. Each import creates a separate managed copy; switching
back with **Import game WAD** reuses standalone progress. Existing profiles,
saves and original input files are preserved. HLE audio needs no DSP firmware.

Your managed NAND, licenses, native progress and launcher choices live in the
per-user **Mega Man 9** preferences directory. Updates reuse that directory.
`WIILLR_USER_DIR` selects an explicit location. Do not overwrite it with a fresh
profile or a test save.

## Settings and mods

Fresh display settings use **Fit to screen**. Original 4:3, 16:9 and 21:9 are
also available. Explicit saved choices persist. The internal-resolution setting
controls native GPU geometry independently of the bitmap artwork's detail.
The intro and menu layout support both Wii 4:3 and widescreen system settings.

**F1** opens in-session settings and pauses the game. **Resume** returns to the
same point and preserves a manually resized window. Configure keyboard and
gamepad mappings under **Controller**. The shared Controller page retains a
HOME binding row, but this package ignores that input because the original
Wii HOME menu is disabled.

The **Mods** page provides optional character switching and quick weapon
switching, both disabled by default:

- With Proto Man DLC installed, a short Select press swaps Mega Man and Proto
  Man when standing safely. Hold Select for two seconds for the original records
  screen. Each character retains separate health, weapon energy and selection
  during the session; lives, acquired weapons and mode remain shared.
- L1/R1, or keyboard Q/E, cycles acquired weapons. Remap these actions in
  Controller settings.

Restart the game after changing gameplay mods. Native saves retain the original
mode's character and helmetless choice and also load with character switching
disabled.

## Wii Menu relationship

This package starts Mega Man 9 directly. The original Wii HOME overlay is
disabled, and this package provides no route to the Wii Menu. Use **F1** for
launcher settings and **Resume** to continue the same game. The separate
[Wii Menu project](https://github.com/mstan/wii-menu-recomp) provides system
controls.

A launcher option to start initially through Wii Menu is not included in this
release. Arbitrary Wii games and broad renderer/upscale performance claims are
outside its qualified scope.

See the engine's [building guide](https://github.com/mstan/wiillr/blob/main/docs/building.md) for desktop source builds.
Mega Man and its original assets belong to their respective rights holders.

## Source build

Initialize the pinned engine recursively, then use its shared entry:

```powershell
git submodule update --init --recursive
python wiillr/tools/title.py --title product.json build --source ORIGINAL_GAME.wad --system-backup ORIGINAL_NAND --build-dir WORK --output-dir OUTPUT --jobs 2
```

The engine verifies the original channel/system content, generates its native
catalog and fetches the pinned public source providers. No private catalog
download is required. Original inputs stay read-only. Windows builds use
MinGW-w64; release builds are optimized. Keep `WORK` outside the source tree.
The engine also owns packaging, dependency closure and license notices.

The default branch and its pins describe the source build. Existing historical
release instructions describe their corresponding release, not this recipe.
Build success is separate from gameplay acceptance. Preserve native saves and
player settings when updating.
