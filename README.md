# Yakuza Kiwami talk bars fix

Removes the black bars that stay at the top and bottom of **story conversations** in
**Yakuza Kiwami** (2025 PC version) on 16:10 screens such as the Steam Deck and other handhelds,
even with [DragonTweak](https://codeberg.org/Lyall/DragonTweak) installed.

DragonTweak already makes the cutscenes full screen. The story conversations draw their own bars
elsewhere in the game (87 px each on a 1200-line screen), and this small ASI plugin turns that off.

## Install

1. Install **DragonTweak** first, by hand or with the
   [AnyAspectRatio](https://github.com/TLin-Y/SteamAnyAspectRatioMods) Decky plugin. Its ASI loader
   (`dinput8.dll`) also loads this fix.
2. Download `YakuzaTalkBars.asi` from the [latest release](../../releases/latest).
3. Copy it into `Yakuza Kiwami R/runtime/media/`, next to `DragonTweak.asi`.
4. On Linux, keep DragonTweak's launch option: `WINEDLLOVERRIDES="dinput8=n,b" %command%`.

To remove it, delete the file.

`YakuzaTalkBars.log`, next to the game's `.exe`, says whether it patched. After a game update that
changes the code it does nothing and says so there.

## Tested

Game version 2.13 (Steam build 21567470), DragonTweak 0.0.6 with `AllScenes = true`, on an Acer
Predator Atlas 8 (1920x1200) with Proton: the start of chapter 1, including the walk with Shinji,
is full screen. Pre-rendered videos keep their bars, as they are 16:9 files.

## How it works

The function at `exe+0x482930` draws two 1280x52 black strips (in the game's 1280x720 UI space)
while a story conversation runs. It has one caller and draws nothing else, so the plugin finds it
by its bytes and makes it return at once. No game files are changed.

## Build

```sh
x86_64-w64-mingw32-gcc -O2 -s -shared -static -o YakuzaTalkBars.asi YakuzaTalkBars.c
```

## Licence

[MIT](LICENSE). Written with an LLM coding assistant (opencode) and tested on the device by
David Melikidze. Not affiliated with SEGA, Lyall or TLin-Y.
