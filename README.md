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

Extract the complete package and open **Mega Man 9**. Choose **Import game
WAD** on Home with your original USA game WAD. In **Settings**, select your
**Wii common key** (a 16-byte file or 32 hexadecimal digits). The chosen WAD is
imported automatically once the key is available. **Play** stays disabled until
both inputs are ready. No NAND backup, BootMii `keys.bin`, BIOS or build tools
are needed for the default route.

The **DLC** selector below the game WAD accepts multiple files or a folder.
DLC is optional; its additional character, stage and difficulty resources are
unavailable without the matching WAD. Imports verify decrypted content hashes
and preserve original tickets, metadata and native progress. No game, DLC,
key, NAND or DSP firmware is included.

The original-system alternative stays hidden until **Settings > Show original
system options** is enabled. Its backup/folder controls then appear on Home.
Use a supported Wii Menu 4.3U backup or extracted NAND containing the game;
an encrypted backup needs matching console keys beside `nand.bin` or in its
BootMii footer. Imports select a separate managed copy. **Import game WAD**
returns to standalone progress. Existing profiles, saves and original files
are preserved.

Your managed NAND, licenses, native progress and launcher choices live in the
per-user **Mega Man 9** preferences directory. Updates reuse that directory.
`WIILLR_USER_DIR` selects an explicit location. Do not overwrite it with a fresh
profile or a test save.

## Settings and mods

Fresh display settings use **Fit to screen**. Original 4:3, 16:9 and 21:9 are
also available. Explicit saved choices persist. The internal-resolution setting
controls native GPU geometry independently of the bitmap artwork's detail.
The intro and title sequence keep their original 4:3 framing, with pillarboxes in wider windows. Menus and gameplay retain their adaptive layouts. Both Wii 4:3 and widescreen system settings are supported.

**F1** opens in-session settings and pauses the game. **Resume** returns to the
same point and preserves a manually resized window. Configure keyboard and
gamepad mappings under **Controller**. The shared Controller page retains a
HOME binding row, but this package ignores that input because the original
Wii HOME menu is disabled.

**Skip Wii Remote warning** is enabled by default on the **Mods** page.
The game starts at the Capcom logo; turn it off to restore the original warning.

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
