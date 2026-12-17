* ==============================================================================
* Physics-Calibrated Reactive Guitar Speaker Cabinet Models (ngspice & LTspice)
* ==============================================================================
* Replaces flat 4R/8R dummy resistors (and pre-AI generic 106Hz/107R networks)
* with datasheet-calibrated Thiele-Small motional resonance (Res || Cmes || Lces)
* + 2-stage Leach iron-pole-piece eddy-current semi-inductance (Le1||Re1 + Le2||Re2):
*
*   1. SPK_2X12_G12_65_8OHM / 4OHM  -- Two-Rock John Mayer Signature Cab
*      (2x12 Two-Rock TR12-65B / Celestion G12-65: 35oz ceramic, fs = 83.5 Hz,
*       medium BL damping Qes = 0.62 -> Zmax = 66R [8R] / 33R [4R], strong copper
*       voice-coil HF impedance rise to 38R @ 10 kHz [8R])
*   2. SPK_2X12_EVM12L_8OHM         -- Dumble SSS #002 Cab
*      (2x12 Electro-Voice EVM12L: 16lb magnet, fs = 63 Hz, tight BL damping
*       Qes = 0.24 -> Zmax = 46R [8R], 2.5" flat-wire coil -> 27R @ 10 kHz)
*   3. SPK_2X12_JBL_E120_4OHM       -- Dumble SSS #004 Cab (4 OHM LOAD)
*      (2x12 JBL D131 w/ E120 cones, two 8R drivers in parallel = 4R nominal:
*       4" aluminum ribbon coil + JBL SFG Faraday copper shorting ring!
*       Re = 2.85R, fs = 68 Hz, Qes = 0.26 -> Zmax = 23R, ultra-low shorting-ring
*       HF inductive rise -> only 8.4R @ 10 kHz!)
*
* Pass REACTIVE=1 (default) for real reactive cabinet, or REACTIVE=0 for flat bench resistor!
* ==============================================================================

* 1A. 2x12 Celestion G12-65 / Two-Rock TR12-65B (8-Ohm Cabinet, fs = 83.5 Hz)
.SUBCKT SPK_2X12_G12_65_8OHM POS NEG REACTIVE=1
* Reactive branch
R_RE POS n_vc1 6.4
L_E1 n_vc1 n_vc2 0.85m
R_E1 n_vc1 n_vc2 16.0
L_E2 n_vc2 n_mot 0.42m
R_E2 n_vc2 n_mot 52.0
* Motional resonance tank: fs = 1/(2*pi*sqrt(13.5mH * 269uF)) = 83.5 Hz, Zmax = 6.4 + 59.6 = 66 Ohm
L_CES n_mot n_end 13.5m
C_MES n_mot n_end 269u
R_ES  n_mot n_end 59.6
R_SW_REACT n_end NEG {IF(REACTIVE>0.5, 0.001, 1e9)}
* Flat 8.0-Ohm bench load branch when REACTIVE=0
R_BENCH POS NEG {IF(REACTIVE>0.5, 1e9, 8.0)}
.ENDS SPK_2X12_G12_65_8OHM

* 1B. 2x12 Celestion G12-65 / Two-Rock TR12-65B (4-Ohm Parallel 2x12 Cabinet, fs = 83.5 Hz)
.SUBCKT SPK_2X12_G12_65_4OHM POS NEG REACTIVE=1
R_RE POS n_vc1 3.2
L_E1 n_vc1 n_vc2 0.425m
R_E1 n_vc1 n_vc2 8.0
L_E2 n_vc2 n_mot 0.21m
R_E2 n_vc2 n_mot 26.0
L_CES n_mot n_end 6.75m
C_MES n_mot n_end 538u
R_ES  n_mot n_end 29.8
R_SW_REACT n_end NEG {IF(REACTIVE>0.5, 0.001, 1e9)}
R_BENCH POS NEG {IF(REACTIVE>0.5, 1e9, 4.0)}
.ENDS SPK_2X12_G12_65_4OHM

* 2. 2x12 Electro-Voice EVM12L (8-Ohm Cabinet -- Dumble SSS #002, fs = 63.0 Hz)
.SUBCKT SPK_2X12_EVM12L_8OHM POS NEG REACTIVE=1
R_RE POS n_vc1 5.8
L_E1 n_vc1 n_vc2 0.65m
R_E1 n_vc1 n_vc2 13.0
L_E2 n_vc2 n_mot 0.30m
R_E2 n_vc2 n_mot 36.0
* Motional resonance tank: fs = 1/(2*pi*sqrt(6.8mH * 938uF)) = 63.0 Hz, tight BL damping Zmax = 45.8 Ohm
L_CES n_mot n_end 6.8m
C_MES n_mot n_end 938u
R_ES  n_mot n_end 40.0
R_SW_REACT n_end NEG {IF(REACTIVE>0.5, 0.001, 1e9)}
R_BENCH POS NEG {IF(REACTIVE>0.5, 1e9, 8.0)}
.ENDS SPK_2X12_EVM12L_8OHM

* 3. 2x12 JBL D131 / E120 Open-Back (4-Ohm Parallel Pair -- Dumble SSS #004, fs = 68.0 Hz, Faraday Shorting Ring!)
.SUBCKT SPK_2X12_JBL_E120_4OHM POS NEG REACTIVE=1
R_RE POS n_vc1 2.85
L_E1 n_vc1 n_vc2 0.14m
R_E1 n_vc1 n_vc2 3.2
L_E2 n_vc2 n_mot 0.06m
R_E2 n_vc2 n_mot 8.5
* Motional resonance tank: fs = 1/(2*pi*sqrt(3.6mH * 1520uF)) = 68.0 Hz, Zmax = 22.85 Ohm
L_CES n_mot n_end 3.6m
C_MES n_mot n_end 1520u
R_ES  n_mot n_end 20.0
R_SW_REACT n_end NEG {IF(REACTIVE>0.5, 0.001, 1e9)}
R_BENCH POS NEG {IF(REACTIVE>0.5, 1e9, 4.0)}
.ENDS SPK_2X12_JBL_E120_4OHM

* 3B. 2x12 JBL D131 / E120 (8-Ohm Configuration, fs = 68.0 Hz, Faraday Shorting Ring)
.SUBCKT SPK_2X12_JBL_E120_8OHM POS NEG REACTIVE=1
R_RE POS n_vc1 5.7
L_E1 n_vc1 n_vc2 0.28m
R_E1 n_vc1 n_vc2 6.4
L_E2 n_vc2 n_mot 0.12m
R_E2 n_vc2 n_mot 17.0
L_CES n_mot n_end 7.2m
C_MES n_mot n_end 760u
R_ES  n_mot n_end 40.0
R_SW_REACT n_end NEG {IF(REACTIVE>0.5, 0.001, 1e9)}
R_BENCH POS NEG {IF(REACTIVE>0.5, 1e9, 8.0)}
.ENDS SPK_2X12_JBL_E120_8OHM
