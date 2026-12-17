# Native `ngspice-47` Master Suite — Dumble SSS & Two-Rock Amplifiers

Fast, AI- and CLI-friendly native `ngspice-47` decks with permanent semantic node names, top-level `.param` front-panel controls, physical multi-spring Accutronics transmission-line reverb tanks, and Thiele-Small + Leach eddy-current reactive speaker cabinet loads.

## Master Amplifier Decks
- **`SSS_002_Verified.cir`** — **Dumble Steel String Singer #002** (11 tubes: `68k||68k = 34k` input, multi-stage `100R` cathode-tail LNFB, `0.30 H` `SP-118` 7×7 step filters, `125A20B` `28.5H:10mH` reverb TX + **wired Accutronics `4AB3C1B` 2-spring long-decay pan** [`T60 = 3.05 s`] w/ `2.2k` secondary-to-cathode feedback across the inductive Type 4A drive coil, dual-CF wet/dry mixer, direct-coupled CF Class AB2 driver into `4× 6L6GC`, and **wired reactive `2×12 EVM12L` speaker load** [`SPK_REACTIVE=1`]).
- **`SSS_004_Verified.cir`** — **Dumble Steel String Singer #004** (`1M + 22k` input + switchable `15.7 V` JFET boost, `9.4M / 20M` plate-to-grid LNFB -> `178.5 kΩ` Miller pickup loading, `100 pF` Bright, DPDT Deep, `2× 0.39 H = 0.78 H` 7×7 step filters, `V2A` Send + `V3 12AT7` + **wired Mojotone/Accutronics `M9AB2C1B` 3-spring medium-decay pan** [`T60 = 2.16 s`] + `V2B` Recovery, `68k` `V4A/V4B` plate mixer, `24k` LTP PI tail, `16 Ω`-tap `4.7k` NFB, and **wired `4 Ω` / `8 Ω` `2×12 JBL D131/E120` Faraday-shorting-ring reactive speaker load** [`SPK_REACTIVE=1`]).
- **`Two_Rock_JM_Signature_Verified.cir`** — **Two-Rock John Mayer Signature (100W)** (ClassicTone `40-16932` PT `B+1..B+6`, `1M + 22k` input w/o `V1A` LNFB, `1nF + 390pF` Mid Boost, `120 pF` Bright, `220k || 470pF` `V1B` treble bleed + `44M` LNFB, `1M/68k` internal dry trimpot, `M1529A1` `28.5H:10mH` reverb TX + **Accutronics `9AB2C1B` 3-spring medium-decay pan** [`T60 = 2.16 s`], `0.022 µF` DC-blocked `68k/68k` mixer, `390R || 1 µF` AC-bypassed PI NFB + `CONTOUR` control, ClassicTone `40-16852` `2kΩ` OT, and **reactive `2×12 Celestion G12-65 / TR12-65B` speaker load**).

## Shared Physics Libraries (`ngspice/lib/`)
- `sss_ngspice_models.inc` — Pure native `ngspice-47` Koren tube models (`7025`/`12AX7`, `5751`, `12AT7`, `6L6GC`), `JFET_SSS004`, log/linear pots, and switches.
- `transformers_sss.inc` — `2,000 Ω CT : 4 / 8 / 16 Ω` 100W output transformers & `28.5H : 10mH` (`22.8k : 8Ω`) reverb driver transformer.
- `reverb_tanks_sss.inc` — **Accutronics `9AB2C1B`** (Type 9, 3-spring, medium decay `T60 = 2.16 s`, inductive `10 Ω @ 1 kHz` Type 9A drive coil & `2,587 Ω @ 1 kHz` Type 9B pickup coil) and **Accutronics `4AB3C1B`** (Type 4, 2-spring, long decay).
- `speakers_reactive.inc` — Thiele-Small motional bass resonance + 2-stage Leach iron-pole-piece eddy-current voice-coil semi-inductance for `2×12 G12-65 / TR12-65B` (`fs = 83.5 Hz`), `2×12 EVM12L` (`fs = 63 Hz`), and `2×12 JBL D131/E120` (`fs = 68 Hz`, Faraday shorting ring).

## Quick Headless Run
```bash
cd ngspice
ngspice -b Two_Rock_JM_Signature_Verified.cir
ngspice -b SSS_004_Verified.cir
ngspice -b SSS_002_Verified.cir
```
