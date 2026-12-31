<p align="center">
  <img src="docs/img/banner.png" alt="CrimsonFX — 1440p, 4K and frame generation for Crimson Desert on PS5" width="100%">
</p>

<p align="center">
  <a href="../../releases"><img src="https://img.shields.io/badge/Download-CrimsonFX%2012-E2463F" alt="Download CrimsonFX 12"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-GPL--3.0--or--later-7D2129" alt="GPL-3.0-or-later license"></a>
  <a href="https://github.com/HSgod/Prism5"><img src="https://img.shields.io/badge/Based%20on-Prism5-5A1720" alt="Based on Prism5"></a>
  <a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Leia%20em-Portugu%C3%AAs-2A0B11" alt="Read in Brazilian Portuguese"></a>
</p>

**CrimsonFX** is an experimental graphics enhancement project designed specifically for **Crimson Desert Enhanced** on already-jailbroken PlayStation 5 consoles.

Based on **[Prism5](https://github.com/HSgod/Prism5)** by HSgod, CrimsonFX focuses on a single game, with tailored resolution controls, frame generation, image refinements and performance monitoring. It is distributed as a single ELF with a dedicated, bilingual web interface.

> [!WARNING]
> **CrimsonFX 12 is a public alpha.** It modifies the running game in memory and may cause visual artifacts, freezes or console crashes. Save your progress before testing. This is an unofficial community project and is not affiliated with Sony or Pearl Abyss.

## Features

| Feature | Description |
| --- | --- |
| **MOTION Frame Generation** | 2× frame generation that uses the game's own motion and depth data, with on-screen text and icon handling. Method by Sword ([ps5-fgng](https://github.com/Swordpdf/ps5-fgng)). Game version 01.000.828 only. |
| **1440p output** | 2560 × 1440 output in Performance mode, using the game's own upscaling. On game version 01.000.568 a 4K option is also shown; on 01.000.828 the original Performance mode already outputs 4K. |
| **FSR 3.1 Frame Generation** | Built-in 2× frame generation. |
| **FSR 3.1 Edge Polish** | Experimental motion-aware edge refinement intended to reduce interpolation artifacts on edges and text during camera movement. |
| **LSFG 4** | Optional Lossless Scaling Frame Generation using compatible user-provided .ngp packs. |
| **On-screen metrics (OSD)** | Real and generated FPS, CPU and SoC temperatures, and resolution, with configurable screen position. An active frame generator is required. |
| **Thermal monitoring** | Temperature readings and an adjustable fan target (55–85 °C), with automatic fallback as described by the project. Automatic console fan control remains the recommended default. |
| **Compatibility checks** | Game-version checks, frame generation available in the original Performance, Balanced and Quality modes after 5 seconds, and features disabled by default. |
| **Web dashboard** | English and Brazilian Portuguese, with downloadable diagnostic reports. |

During synthetic PC tests simulating camera movement, the experimental Edge Polish pass reduced average image error by approximately 50% relative to the original comparison method. This is a preliminary result from a simulated test, not a measured 50% visual improvement during PS5 gameplay.

<p align="center">
  <img src="docs/img/page.png" alt="CrimsonFX web interface showing 1440p output and frame generation metrics" width="360">
</p>
<p align="center"><em>CrimsonFX web dashboard — resolution, real/generated FPS, temperature and frame-generation controls.</em></p>

## Compatibility

| Component | Tested configuration |
| --- | --- |
| Console | Base PS5 |
| Firmware | 12.40 |
| Game | Crimson Desert Enhanced |
| Title ID | PPSA25286 |
| Game version | 01.000.568 and 01.000.828 |
| Display | 4K, 60 Hz TV; SDR and HDR |

Other game versions, firmware versions, PS5 Pro and 120 Hz displays have not been validated. Compatibility and performance on untested configurations are not guaranteed.

## Quick start

1. Restart the PS5. Download `CrimsonFX_12.elf` from [Releases](../../releases) and send it with your existing payload loader. The game may already be running or closed.
2. On the same trusted local network, open `http://<PS5-IP>:8568`. Do not expose this interface to the public internet.
3. In the game's graphics settings, choose **Balanced** and wait 5 seconds.
4. Select **MOTION** and press **Apply**. If no generated frames appear, switch HDR once in the PS5 settings.

This is the suggested setup, and it does not change the game's resolution.

**Optional 1440p output:** turn the generator off, select **1440p** and press **Apply**. In the game, stay in **Balanced** for 5 seconds, then switch to **Performance**. Then turn the generator on again.

**To return to the original graphics settings:** disable frame generation, turn the resolution option off, and switch the graphics mode in the game's settings.

Do not use CrimsonFX alongside Prism5 or another graphics payload.

## Preliminary performance results

| Output target / configuration | Observed FPS |
| --- | ---: |
| 4K, FG disabled | ≈ 45–51 |
| 1440p, FG disabled | ≈ 51–52 |
| 4K + LSFG 4 | ≈ 30 real + 30 generated |
| 1440p + FSR 3.1 FG | ≈ 30 real + 30 generated |
| Balanced + MOTION | ≈ 30 real + 30 generated |
| Quality + MOTION | ≈ 28 real, 46 total |

MOTION took about 2.8 ms of GPU time per frame in Balanced; LSFG 4 took about 8.9 ms.

In one LSFG 4 session targeting 4K output, the reported average was **59.4 FPS**, with a minimum of **55.8 FPS**.

> [!NOTE]
> These preliminary observations come from one base PS5 before the final build. They are not a controlled benchmark or validation of the final release. Results may vary by scene, configuration and session.
>
> Output resolution is not the same as native internal rendering resolution. Frame generation can improve perceived motion smoothness, but approximately 30 real + 30 generated FPS does not provide the same responsiveness as native 60 FPS.

## Optional LSFG 4 support

LSFG 4 requires your own licensed copy of Lossless Scaling, version **3.3.0.0**.

### How to generate the LSFG 4 pack

1. In Steam, select Lossless Scaling → Manage → Browse local files.
2. Locate `Lossless.dll`.
3. Open the [FGNG Pack Builder](https://swordpdf.github.io/ps5-fgng/builder/).
4. Select your desired resolution:
   - **1080p (1920 × 1080)**
   - **1440p (2560 × 1440)**
   - **4K (3840 × 2160)**
5. Set Flow Scale to **50%** as a recommended starting point.
6. Select your own `Lossless.dll`.
7. Download the generated `lsfg4.ngp`.

According to the builder's documentation, processing takes place locally in your browser.

Create a separate compatible pack for each resolution. The available pack resolutions do not imply that every configuration has been validated on CrimsonFX.

**Do not redistribute Lossless.dll or generated NGP packs.**

## Known limitations

- MOTION may still show artifacts around the character, and on icons in the instant they appear.
- MOTION is 2× only and requires game version 01.000.828.
- Quality mode is too heavy for a steady 30 real FPS, with any generator.
- Foliage, fine details and rapid camera movements may still produce interpolation artifacts.
- On-screen metrics currently require an active frame generator.
- Some sessions may require an HDR transition before frame generation begins.
- Compatibility is limited to the reported test environment.
- Stability is not guaranteed in this experimental release.

## Roadmap

CrimsonFX is a hobby project, developed to contribute to the PS5 homebrew community. Planned improvements include:

- [ ] On-screen metrics independent of frame generation.
- [ ] Further FSR 3.1 motion and edge refinements.
- [ ] FSR 3.1 using the game's motion data.
- [ ] Controller shortcuts.
- [ ] Testing of newer game versions, additional console models and refresh rates.

These are development goals, not release commitments.

## Building

On Linux or WSL, from the repository directory:

```bash
make test
bash scripts/build_crimsonfx.sh --setup   # first time only
bash scripts/build_crimsonfx.sh
```

See [CHANGES.md](CHANGES.md) for a summary of the modifications made to Prism5.

## Reporting issues

Open an [issue](../../issues) and include:

- Console model and firmware.
- Game Title ID and version.
- CrimsonFX version, output resolution and frame-generation mode.
- HDR/SDR state and the steps required to reproduce the issue.
- Expected behavior, actual behavior and the relevant diagnostic report.

Review reports and logs before posting them. Remove personal information, account identifiers and private network details. Do not upload proprietary DLLs or .ngp packs.

## Uninstalling

Restart the PS5. To remove saved CrimsonFX settings, delete the `/data/crimsonfx` directory. Preserve any user-provided packs that you wish to keep before deleting it.

## Credits and acknowledgments

CrimsonFX is a modified version of **[Prism5](https://github.com/HSgod/Prism5)** (GPL-3.0-or-later), which provides the foundation for its loader, in-game module, frame pacing, FSR 3.1 FG, LSFG 4 integration and browser interface.

Special thanks to **HSgod** for making Prism5 publicly available and for sharing his work with the community. CrimsonFX would not exist without these contributions.

- **[HSgod](https://github.com/HSgod)** — [Prism5](https://github.com/HSgod/Prism5) and [ViceTuner](https://github.com/HSgod/ViceTuner).
- **[X1NONs](https://github.com/X1NONs/PrefBar)** — PrefBar (GPL-3.0), FPS counter, sensors and fan access; PrefBar also credits [etaHEN](https://github.com/etaHEN/etaHEN), OnionHEN, PHU Games Tools and [Common FPS](https://github.com/porhe911/Common-FPS-for-PS5).
- **[Swordpdf](https://github.com/Swordpdf)**, **[bsk193](https://github.com/bsk193)** and contributors — [ps5-fgng](https://github.com/Swordpdf/ps5-fgng) and ps5-mvfg (GPL-3.0), LSFG 4 runtime, pack format and builder, and the method behind MOTION.
- **newHeath** — pbz-fg, reference for frame generation from game motion data.
- **Mihawk-99** — libps5vk (GPL-3.0), PS5 Vulkan driver.
- **BlackBearReloaded** — ps5-native-tool (GPL-3.0), module linking.
- **[windystrife](https://github.com/windystrife/ps5-vicefx)** — ps5-vicefx (GPL-3.0).
- **[Lilpez and melon0918](https://github.com/Lilpez/LPZ-Framegen)** — LPZ-Framegen (GPL-3.0).
- **[AMD FidelityFX SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK)** — FSR 3.1 (MIT).
- **John Törnblom and the [ps5-payload-dev](https://github.com/ps5-payload-dev/sdk) contributors** — PS5 Payload SDK; **Mesa** and the **Khronos Group** — graphics headers and tools.

**Douglas Fernandes da Silva** — CrimsonFX development, game-specific refinements and PS5 testing. Development was assisted by Claude (Anthropic).

[Full Prism5 credits](docs/prism5/README.md) · [Font attribution](web/FONTS.md) · [Changes from Prism5](CHANGES.md)

## License

CrimsonFX is released under the **[GNU General Public License v3.0 or later (GPL-3.0-or-later)](LICENSE)**. Third-party components retain their respective licenses and attribution notices.

This project is not affiliated with Sony or Pearl Abyss. Crimson Desert is a trademark of Pearl Abyss. Game files, Lossless Scaling binaries and proprietary Sony files are not intended for distribution with this project.
