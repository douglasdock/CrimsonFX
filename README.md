<p align="center">
  <img src="docs/img/banner.png" alt="CrimsonFX: 1440p, 4K and frame generation for Crimson Desert on PS5" width="100%">
</p>

<p align="center">
  <a href="../../releases"><img src="https://img.shields.io/badge/Download-CrimsonFX%2007-E2463F" alt="Download"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-GPL--3.0--or--later-7D2129" alt="License"></a>
  <a href="https://github.com/HSgod/Prism5"><img src="https://img.shields.io/badge/Based%20on-Prism5-5A1720" alt="Based on Prism5"></a>
  <a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Leia%20em-Portugu%C3%AAs-2A0B11" alt="Leia em português"></a>
</p>

Resolution and frame-generation tool made only for **Crimson Desert Enhanced** on jailbroken PlayStation 5 consoles. It is a single `CrimsonFX_07.elf` with a browser page on port `8568`. It is based on **[Prism5](https://github.com/HSgod/Prism5)** by HSgod and focuses on one game, which makes it easier to adjust and test.

> ❗ **CrimsonFX 07, first public version.** It changes the running game in memory and can crash the console, so save first. Tested only on a **base PS5, firmware 12.40, game version 01.000.568 and a 60 Hz TV**. Unofficial, not affiliated with Pearl Abyss or Sony.

## Quick start

1. Restart the PS5. Download `CrimsonFX_07.elf` from [Releases](../../releases) and send it with your payload loader, with the game open or closed.
2. On the same trusted network, open `http://<PS5-IP>:8568`. Keep this port off the public internet.
3. Choose **1440p** or **4K** and press **Apply** at the bottom of the page.
4. In the game, set the graphics to **Balanced**, wait 5 seconds, then switch to **Performance**.
5. Choose a generator and press **Apply**. If no generated frames appear, switch HDR once in the PS5 settings.

**Back to normal:** turn the generator off, turn the resolution off, then switch the graphics mode in the game menu. Do not run CrimsonFX together with Prism5 or another video payload.

## Features

- **1440p and 4K output:** Performance mode goes from 1080p to `2560x1440` or `3840x2160` with the game's own upscaling. You can switch between them without closing the game.
- **FSR 3.1 Frame Generation:** included and ready to use at `x2`.
- **Edge polish:** a new FSR 3.1 pass that checks nearby motion where edges do not match. In simulated camera turns on a PC, it cut the average image error by about half.
- **Lossless Scaling Frame Generation 4 (LSFG 4):** works with your own `.ngp` file for 1080p, 1440p or 4K. Send it from the page, and CrimsonFX picks the right one by size.
- **TV metrics:** FPS (real + generated), CPU and SoC temperature, and resolution, in the corner you choose. They need a generator turned on.
- **Fan target:** from 55 to 85 °C, going back to the console's own setting if it gets too hot.
- **Safety checks:** unsupported game versions are left alone, generators unlock only in Performance mode, and everything starts off.
- **Page in English and Portuguese**, with a report you can download.

## Results on a base PS5

| Mode | Real + generated FPS |
|---|---|
| 4K, no generator | about 45 to 51 |
| 1440p, no generator | about 51 to 52 |
| 4K + LSFG 4 | 30 + 30 (average 59.4, lowest 55.8 in one session) |
| 1440p + FSR 3.1 FG | 30 + 30 |

These numbers come from one console, before the final build. On a 60 Hz TV, motion looks smoother but the controls still respond like 30 FPS.

## LSFG 4 files

Build your file with [Swordpdf's builder](https://swordpdf.github.io/ps5-fgng/builder/) and **your own copy** of Lossless Scaling (tested with 3.3.0.0 and 50% Flow Scale). Make one for each resolution you use. This project does not include, share or accept `Lossless.dll` or `.ngp` files.

## Known issues

- Leaves and fine detail can still show small errors in fast camera turns.
- The game may need one HDR switch before generated frames appear.
- PS5 Pro, other firmwares and 120 Hz TVs have not been tested.

## Planned

This is a hobby project. We plan to keep improving it with time, without promises:

- TV metrics without a generator
- Finer FSR 3.1 edges and detail
- A **MOTION** generator that uses the game's own motion data
- Controller shortcuts
- Support for newer game versions, and tests on more consoles and TVs

## Building and reporting

```bash
make test
bash scripts/build_crimsonfx07.sh --setup   # first time only
bash scripts/build_crimsonfx07.sh
```

Found a problem? Open an [issue](../../issues) with your console, firmware, game version and the report from the page. To remove everything, restart the PS5 and delete `/data/crimsonfx`.

## Credits

CrimsonFX (`GPL-3.0-or-later`) is a modified version of **[HSgod/Prism5](https://github.com/HSgod/Prism5)** (`GPL-3.0-or-later`), which provides the loader, in-game module, frame pacing, FSR 3.1 FG, LSFG 4 integration and the page. [CHANGES.md](CHANGES.md) lists what is different. Thank you to everyone who shares this work:

- **[HSgod](https://github.com/HSgod)** for **Prism5** and **[ViceTuner](https://github.com/HSgod/ViceTuner)**.
- **[X1NONs](https://github.com/X1NONs/PrefBar)** (`PrefBar`, `GPL-3.0`) for the FPS counter, sensors and fan access, which also credits **[etaHEN](https://github.com/etaHEN/etaHEN)**, **OnionHEN**, **PHU Games Tools** and **[Common FPS](https://github.com/porhe911/Common-FPS-for-PS5)**.
- **[Swordpdf](https://github.com/Swordpdf)**, **[bsk193](https://github.com/bsk193)** and contributors (**[`ps5-fgng`](https://github.com/Swordpdf/ps5-fgng)** and `ps5-mvfg`, `GPL-3.0`) for the LSFG 4 runtime, file format and builder.
- **Mihawk-99** (`libps5vk`, `GPL-3.0`) for the PS5 Vulkan driver, and **BlackBearReloaded** (`ps5-native-tool`, `GPL-3.0`) for module linking.
- **[windystrife](https://github.com/windystrife/ps5-vicefx)** (`ps5-vicefx`, `GPL-3.0`) and **[Lilpez & melon0918](https://github.com/Lilpez/LPZ-Framegen)** (`LPZ-Framegen`, `GPL-3.0`) for work used by Prism5.
- **[AMD FidelityFX SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK)** (`MIT`) for FSR 3.1.
- **[ps5-payload-dev](https://github.com/ps5-payload-dev/sdk)** for the PS5 Payload SDK, plus **Mesa** and the **Khronos Group** for graphics headers.
- **Douglas Fernandes da Silva** for CrimsonFX and all the PS5 testing. The code was written with help from Claude, by Anthropic.

[Full Prism5 credits](docs/prism5/README.md) · [Fonts](web/FONTS.md)

## License

Released under **[GPL-3.0-or-later](LICENSE)**. If you share a modified version, keep the credits and share its source. No game files, `Lossless.dll` or Sony files are included. Crimson Desert is a trademark of Pearl Abyss.
