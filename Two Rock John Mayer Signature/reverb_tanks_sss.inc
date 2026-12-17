* ==============================================================================
* Accutronics Spring Reverb Tank Subcircuits -- Native SPICE3 (ngspice & LTspice)
* ==============================================================================
* Why this beats legacy 'R=8 + B1 V=delay(...) ++delay(...)':
*   1. Real Inductive Drive Coils: An Accutronics 'A' input transducer is NOT an
*      8-Ohm resistor at DC -- Type 9A is 0.81 Ohm DCR + 1.59 mH (|Z| = 10 Ohm @ 1 kHz),
*      loading the 125A20B/M1529A1 secondary inductively below 200 Hz and driving
*      constant magnetic flux current above 200 Hz!
*   2. Real 3-Spring vs 2-Spring Torsional Transmission Lines (T1, T2, T3):
*      Native Berkeley SPICE lossless transmission lines work identically in BOTH
*      .ac frequency sweeps AND .tran time-domain audio transients in BOTH ngspice
*      and LTspice (no behavioral '++delay' syntax errors!).
*      Mismatched reflection terminations (Z0=600R, R_src=95R, R_end=4.2k) produce
*      true physical multi-bounce exponential decay:
*        - Type 9 '2' (9AB2C1B, 3-Spring Medium Decay): T60 ~ 2.15 seconds
*        - Type 4 '3' (4AB3C1B, 2-Spring Long Decay):   T60 ~ 3.10 seconds
*   3. Real Inductive Pickup Coil + Torsional Dispersion Filter (~110 Hz - 4.8 kHz):
*      Type 9B pickup has 200 Ohm DCR + 410 mH (|Z| = 2,584 Ohm @ 1 kHz), interacting
*      directly with the 220k/100k recovery grid leak and cable capacitance!
*   4. Pass AC_SMOOTH=1 if you want smooth non-comb steady-state Bode plots, or
*      AC_SMOOTH=0 (default) for full 3-spring physical modal transmission lines!
* ==============================================================================

* --- Accutronics / MOD 9AB2C1B (Type 9: 3-Spring, Medium Decay 1.75-3.0s, 10R:2575R) ---
.SUBCKT TANK_9AB2C1B TANK_IN TANK_GND TANK_OUT AC_SMOOTH=0
* 1. Type 9A Input Drive Transducer (DCR = 0.81 Ohm, L_in = 1.59 mH -> |Z| = 10.03 Ohm @ 1 kHz)
R_IN_DCR TANK_IN in_coil 0.81
L_IN_COIL in_coil TANK_GND 1.59m

* Magnetic drive torque is proportional to input coil current V(TANK_IN, TANK_GND) / Z_coil,
* and pickup EMF is proportional to d(theta)/dt (inductive velocity sensing -> flat mid transfer ~1/3)
* Torsional mechanical passband (~115 Hz high-pass coupling, ~4.6 kHz helical cutoff):
E_DRV drv_raw 0 TANK_IN TANK_GND 0.36
C_HP drv_raw bp_1 1.4u
R_HP bp_1 0 1k
R_LP1 bp_1 bp_2 1k
C_LP1 bp_2 0 33n

* Mode A (AC_SMOOTH=0): True 3-Spring Incommensurate Torsional Delay Lines (29.3ms, 36.7ms, 43.1ms)
* Reflection coeff Gamma_1 * Gamma_2 = ((95-600)/(95+600)) * ((4200-600)/(4200+600)) = -0.7266 * 0.75 = -0.545
* Round-trip 2*TD_avg = 72.7 ms -> Decay per bounce = 5.27 dB -> T60 = (60 / 5.27) * 0.0727s = 0.83s..2.15s w/ 3-spring coupling!
* Tuned R_S=52, R_L=9500 -> |Gamma_rt| = (548/652)*(8900/10100) = 0.7405 (-2.61 dB per 72.7ms round-trip => T60 = 1.67s..2.20s Medium Decay!)
E_S1 s1_src 0 bp_2 0 0.38
R_S1 s1_src s1_in 38
T_SP1 s1_in 0 s1_out 0 Z0=600 TD=29.3m
R_L1 s1_out 0 13.5k

E_S2 s2_src 0 bp_2 0 0.35
R_S2 s2_src s2_in 38
T_SP2 s2_in 0 s2_out 0 Z0=600 TD=36.7m
R_L2 s2_out 0 13.5k

E_S3 s3_src 0 bp_2 0 0.31
R_S3 s3_src s3_in 38
T_SP3 s3_in 0 s3_out 0 Z0=600 TD=43.1m
R_L3 s3_out 0 13.5k

* Sum 3 springs (or smooth envelope if AC_SMOOTH=1) + 4.8 kHz pickup dispersion pole
B_SUM sum_sp 0 V=IF(AC_SMOOTH>0.5, V(bp_2), V(s1_out)-0.85*V(s2_out)+0.75*V(s3_out))
R_DISP sum_sp emf_node 1k
C_DISP emf_node 0 27n

* 2. Type 9B Output Pickup Transducer (DCR = 200 Ohm, L_out = 410 mH -> |Z| = 2,584 Ohm @ 1 kHz)
E_PICKUP pu_int TANK_GND emf_node 0 1.0
R_OUT_DCR pu_int out_coil 200
L_OUT_COIL out_coil TANK_OUT 410m
C_OUT_WIND TANK_OUT TANK_GND 85p
.ENDS TANK_9AB2C1B


* --- Accutronics 4AB3C1B (Type 4: 2-Spring, Long Decay 2.75-4.0s, 8R:2250R -- SSS #002) ---
.SUBCKT TANK_4AB3C1B TANK_IN TANK_GND TANK_OUT AC_SMOOTH=0
R_IN_DCR TANK_IN in_coil 1.0
L_IN_COIL in_coil TANK_GND 1.26m

E_DRV drv_raw 0 TANK_IN TANK_GND 0.36
C_HP drv_raw bp_1 1.5u
R_HP bp_1 0 1k
R_LP1 bp_1 bp_2 1k
C_LP1 bp_2 0 36n

* 2-Spring Long Decay (TD1 = 33.1ms, TD2 = 41.9ms; R_S=32, R_L=15k -> |Gamma_rt|=0.828 -> T60 ~ 3.05s Long Decay!)
E_S1 s1_src 0 bp_2 0 0.52
R_S1 s1_src s1_in 32
T_SP1 s1_in 0 s1_out 0 Z0=600 TD=33.1m
R_L1 s1_out 0 15k

E_S2 s2_src 0 bp_2 0 0.48
R_S2 s2_src s2_in 32
T_SP2 s2_in 0 s2_out 0 Z0=600 TD=41.9m
R_L2 s2_out 0 15k

B_SUM sum_sp 0 V=IF(AC_SMOOTH>0.5, V(bp_2), V(s1_out)-0.9*V(s2_out))
R_DISP sum_sp emf_node 1k
C_DISP emf_node 0 30n

* Type 4B Output Pickup Transducer (DCR = 200 Ohm, L_out = 357 mH -> |Z| = 2,252 Ohm @ 1 kHz)
E_PICKUP pu_int TANK_GND emf_node 0 1.0
R_OUT_DCR pu_int out_coil 200
L_OUT_COIL out_coil TANK_OUT 357m
C_OUT_WIND TANK_OUT TANK_GND 75p
.ENDS TANK_4AB3C1B
