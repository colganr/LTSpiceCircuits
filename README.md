# Guitar Amplifier & Effect SPICE Circuits (`LTspice 26.2+` & `ngspice-47`)

By **Ryan Colgan — [The Tone Geek](https://www.thetonegeek.com)**

Verified, self-contained **LTspice (`.asc`)** and native **`ngspice-47` (`.cir`)** circuit models for boutique & vintage guitar amplifiers and effects — featuring physics-calibrated **Accutronics multi-spring transmission-line reverb pans** (`9AB2C1B` 3-spring medium decay & `4AB3C1B` 2-spring long decay) and **Thiele-Small + Leach eddy-current reactive 2×12 speaker cabinet loads** (`Celestion G12-65 / TR12-65B`, `Electro-Voice EVM12L`, and `JBL D131 / E120`).

---

## Amplifier & Effect Directories

| Directory | Circuit / Hardware Modeled | Key Highlights |
| :--- | :--- | :--- |
| **`Dumble Steel String Singer sn002/`** | **Dumble Steel String Singer #002** (`SSS No 002.asc`) | Cross-verified 1:1 against built DIYLC layout & **351-capture blind validation vs. Neural DSP Headroom Hero** (`0.862 dB` untouched holdout, `0.382 dB` NOR nonlinear compression, `-18.88 dB` median Strat DI null): `68k\|\|68k` input, cathode-tail LNFB, `0.30 H` `SP-118` 7×7 step filters, **`5 µF` Filter Recovery (`C46`/`C_V2A_K`) / `1 µF` Reverb Mixer (`C48`/`C_V3A_WET_K`)**, `125A20B` `28.5H:10mH` reverb TX + **wired Accutronics `4AB3C1B` 2-spring long-decay pan** w/ `2.2k` secondary-to-cathode feedback across the inductive Type 4A drive coil, dual-CF wet/dry mixer, direct-coupled CF Class AB2 output driver (`4× 6L6GC`), and **wired reactive `2×12 EVM12L` (`8 Ω`) cabinet load** (`SPK_REACTIVE=1`). |
| **`Dumble Steel String Singer sn004/`** | **Dumble Steel String Singer #004** (`SSS No 004.asc`) | Verified against 4-sheet schematic & real `#004` chassis (`sss51.jpg`): switchable `15.7 V` JFET boost, `1M + 22k` input, `9.4M / 20M` plate-to-grid LNFB (`178.5 kΩ` pickup loading), `100 pF` Bright, `2× 0.39 H` (`0.78 H`) 7×7 step filters, **wired Mojotone/Accutronics `M9AB2C1B` 3-spring medium-decay pan**, `68k` `V4A/V4B` plate mixer, `24k` LTP PI, `16 Ω`-tap `4.7k` NFB, and **wired reactive `2×12 JBL D131/E120` (`4 Ω` / `8 Ω` Faraday shorting ring) cabinet load** (`SPK_REACTIVE=1`). |
| **`Two Rock John Mayer Signature/`** | **Two-Rock John Mayer Signature (100W)** (`Two Rock John Mayer Signature.asc` + `JM Fetzer Valve.asc`) | Verified against real 2019 teardown: ClassicTone `40-16932` PT (`B+1..B+6`), `1nF + 390pF` Mid Boost, `120 pF` Bright, `220k \|\| 470pF` `V1B` treble bleed, `1M/68k` dry trimpot, `M1529A1` `28.5H:10mH` TX + **Accutronics `9AB2C1B` 3-spring medium-decay pan**, `0.022 µF` DC-blocked `68k/68k` mixer, `390R \|\| 1 µF` AC-bypassed PI NFB + `CONTOUR`, ClassicTone `40-16852` `2kΩ` OT, and **reactive `2×12 G12-65 / TR12-65B` speaker load**. |
| **`ngspice/`** | **Native `ngspice-47` Master Suite** (`SSS_002_Verified.cir`, `SSS_004_Verified.cir`, `Two_Rock_JM_Signature_Verified.cir`) | Semantic node names, `< 0.1 s` batch CLI execution (`ngspice -b`), shared `reverb_tanks_sss.inc` & `speakers_reactive.inc` physics libraries, and `.asc` → `ngspice` converter/linter. |
| **`Dumble FET/`** | **Dumble JFET Input Preamp** (`Dumble FET.asc`) | Standalone `2N4416` FET boost circuit (`3.3Meg` / `1Meg` SPICE megaohm units verified). |
| **`BOX_A_LATOR_LTSPICE/`** | **The Tone Geek Box-A-Later Active FX Loop** (`box-a-lator.asc`) | `TL072` buffered series effects loop (`Send`/`Return`/`Level` recovery). |
| **`Super-Puss/`** | **Analog Delay Input & Tone Study** (`Draft1.asc`, `Tone Circuit.asc`) | `J201` input buffer & active op-amp tone filter (`1Meg` SPICE unit verified). |
| **`LTSpice Components/`** | **Archived Tube, Transformer & Symbol Libraries** | Reference tube models, transformer worksheets, and historical archive zips. |

---

## Live Interactive Browser SPICE + Real-Time IR Audio Lab
Try the interactive SSS #002 vs. SSS #004 circuit & real-time impulse-response audio simulator online at:
https://www.thetonegeek.com/sss-002
