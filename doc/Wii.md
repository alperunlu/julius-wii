# Julius for Nintendo Wii

Requires the Homebrew Channel.

Copy the `apps/julius` folder from `julius-<version>-wii.zip` to the root of your SD card, and copy the Caesar 3 files
into `sd:/apps/julius/`. The SD card must be formatted as FAT32.

The game files that are needed are the same as on other platforms, see [RUNNING.md](RUNNING.md).

## Controls

Use the Wii Remote pointed at the sensor bar to move the cursor.

| Button | Action |
|---|---|
| A / B | Left / right click |
| D-pad | Scroll map and windows |
| 1 | Pause |
| 2 | Rotate map right |
| + / - | Game speed up / down |
| Home | Quit |
| Nunchuk stick | Scroll map and windows |
| Nunchuk C | Rotate map left |
| Nunchuk Z | Cycle legions |

## Building

Install [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the following packages:

	$ dkp-pacman -S wii-cmake wii-pkg-config wii-sdl2 wii-sdl2_mixer libogc gamecube-tools

Then build:

	$ /opt/devkitpro/portlibs/wii/bin/powerpc-eabi-cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DTARGET_PLATFORM=wii
	$ cmake --build build

This creates `build/julius.dol`. To install, rename it to `boot.dol` and put it in `sd:/apps/julius/` together with
`res/wii/meta.xml` and `res/wii/icon.png`.

## Running in Dolphin Emulator

Dolphin emulates the Wii's SD card through a virtual `.raw` image that can be synced with a local folder:

1. Create a folder on your PC (for example `julius-sd`) and copy your Caesar 3 data files into it (or into `julius-sd/apps/julius/`).
2. In Dolphin, open **Config → Wii → SD Card Settings**:
   - Check **Insert SD Card** and **Automatically Sync with Folder**.
   - Keep **SD Card Path** pointing to a `.raw` file (e.g. `sd.raw` inside Dolphin's `Wii/` user directory).
   - Set **SD Sync Folder** to your `julius-sd` folder.
   - Set **SD Card File Size** to `1 GiB` or `2 GiB` and click **Convert Folder to SD Card Now**.
3. Open **Controllers → Wii Remote 1 → Emulated Wii Remote** (default PC mouse controls the Wii Remote IR pointer, left click is `A`, right click is `B`, arrow keys are D-pad, `1`/`2` are `1`/`2`, `Q`/`E` are `-`/`+`).
4. Load `build/julius.dol` via **File → Open**.

