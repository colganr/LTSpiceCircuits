* ============================================================================
* Dumble Steel String Singer Transformers — Native ngspice-47 Subcircuits
* ============================================================================

* 1A. ClassicTone 40-18102 / Fender Twin Reverb 100W Output Transformer (SSS #002)
*     2000 Ohm CT Primary (4x 6L6GC) -> 8 Ohm (S8) & 4 Ohm NFB Tap (S4), Common (COM)
.SUBCKT XFMR_OT_2K_4_8 P1 CT P2 S8 COM S4
LP1 P1 p1_i 10.0
RP1 p1_i CT 35.0
RP2 CT p2_i 35.0
LP2 p2_i P2 10.0
LS8 S8 s8_i 0.16
RS8 s8_i COM 0.05
LS4 S4 s4_i 0.08
RS4 s4_i COM 0.03
CP1 P1 P2 350p
K12 LP1 LP2 0.99995
K13 LP1 LS8 0.99995
K14 LP1 LS4 0.99995
K23 LP2 LS8 0.99995
K24 LP2 LS4 0.99995
K34 LS8 LS4 0.99995
.ENDS XFMR_OT_2K_4_8

* 1B. Dumble SSS #004 / Sterling 100W Multi-Tap Output Transformer
*     2000 Ohm CT Primary (4x 6L6GC) -> 4 Ohm (S4), 8 Ohm (S8), & 16 Ohm NFB Tap (S16)
*     Lp_total = 40.0H (10H + 10H coupled) => Ls4 = 0.08H, Ls8 = 0.16H, Ls16 = 0.32H
.SUBCKT XFMR_OT_2K_4_8_16 P1 CT P2 S16 S8 S4 COM
LP1 P1 p1_i 10.0
RP1 p1_i CT 35.0
RP2 CT p2_i 35.0
LP2 p2_i P2 10.0
LS16 S16 s16_i 0.32
RS16 s16_i COM 0.09
LS8 S8 s8_i 0.16
RS8 s8_i COM 0.05
LS4 S4 s4_i 0.08
RS4 s4_i COM 0.03
CP1 P1 P2 350p
K12 LP1 LP2 0.99995
K1_16 LP1 LS16 0.99995
K2_16 LP2 LS16 0.99995
K1_8 LP1 LS8 0.99995
K2_8 LP2 LS8 0.99995
K1_4 LP1 LS4 0.99995
K2_4 LP2 LS4 0.99995
K16_8 LS16 LS8 0.99995
K16_4 LS16 LS4 0.99995
K8_4 LS8 LS4 0.99995
.ENDS XFMR_OT_2K_4_8_16

* 2. ClassicTone 40-18034 / Fender 125A20B (022921) Single-Ended Reverb Transformer
*    Rated 22,800 Ohm Primary : 8 Ohm Secondary (Impedance ratio 2850:1, Turns 53.39:1)
*    Parameterized L1/L2 so you can compare Real 125A20B (28.5H : 10mH, DCR 700R/1R)
*    against legacy LTspice approximation (2.0H : 0.5mH, DCR 100R/1R).
.SUBCKT XFMR_REV_125A20B P_BPLUS P_PLATE SEC_GND SEC_OUT L1=28.5 L2=0.01 R1=700 R2=1.0 K=0.999
LP P_BPLUS p_i {L1}
RP p_i P_PLATE {R1}
LS SEC_GND s_i {L2}
RS s_i SEC_OUT {R2}
KPS LP LS {K}
.ENDS XFMR_REV_125A20B
