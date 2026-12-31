# Changes from Prism5

CrimsonFX is a modified version of [Prism5](https://github.com/HSgod/Prism5) v0.2.0-alpha by HSgod, changed in December 2026
by Douglas Fernandes da Silva. The original Prism5 documents are in `docs/prism5`.

## Added
- Crimson Desert resolution control (1080p to 1440p or 4K) with version checks: `src/loader/crimson*`
- FPS, temperatures and fan target, from PrefBar: `src/loader/cfx_hw*`
- LSFG 4 file recognition, choice and upload from the page: `src/loader/cfx_packs*`
- English and Portuguese page and TV messages: `src/loader/cfx_lang.c`, `web/`
- TV metrics: `src/gpu/cfx_osd*`, `src/gpu/shaders/opti_cfx_osd.comp`, `src/gpu/shaders/opti_cfx_real.comp`
- FSR 3.1 edge polish: `third_party/shaders/opti_fg_cfx_edge.comp`, from `opti_fg_fsr3_interp.comp`
- MOTION frame generation, using the method from ps5-fgng/ps5-mvfg by Sword: `src/gpu/cfx_motion*`, `src/loader/cfx_map*`, `src/loader/cfx_tap.h`, `tools/`, `third_party/shaders/opti_cfx_mv_*.comp`, `cfx_mv.glsl`

## Changed
- LSFG 4 frame preparation runs every 2 ms instead of 10 ms: `src/module/module_main.c`
- Works only with Crimson Desert, on its own port (8568) and its own folder (`/data/crimsonfx`)
- Generators unlock 5 seconds after an original graphics mode is recognized; everything starts off
- New look for the page. Prism5 upscalers are not offered, because the game does the upscaling

## Removed
- Grand Theft Auto VI profile, DLSS and FSR 4 pack scripts, and the Prism5 guides that do not apply here. Page options that do nothing in this game are hidden

## Versions
- 12: MOTION, generators in all original graphics modes, steadier TV metrics with LSFG 4 in 4K, cleaner page and project
- 09 to 11: private tests
- 08.1: support for game version 01.000.828, keeping 01.000.568. The version is now recognized from the game code
- 07: first public version. One Apply button, clean source frame for LSFG 4 with TV metrics, clearer resolution steps
- 01 to 06: private tests
