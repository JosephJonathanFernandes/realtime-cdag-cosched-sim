# Milestone 9 Empirical Experiment Summary

> **Methodological Note:** All results below are empirical simulation measurements across
> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`
> is the maximum observed tardiness, not a proven worst-case bound. Paired Wilcoxon signed-rank
> p-values use a two-sided tie-corrected normal approximation (`p = 1.0` when all paired diffs are 0).

## A_CCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.1 | B1: G-EDF+FIFO | 0.07 ± 0.13 | 0.0 | 0.0 | 0.253 | 4660 |
| 0.1 | B2: G-EDF+EDFNet | 0.07 ± 0.13 | 0.0 | 0.0 | 0.254 | 4694 |
| 0.1 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 9042 |
| 0.1 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 10132 |
| 0.1 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 13498 |
| 0.1 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 13923 |
| 0.1 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 14161 |
| 0.1 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 13161 |
| 0.1 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 13291 |
| 1.0 | B1: G-EDF+FIFO | 98.40 ± 0.44 | 6788.2 | 8814.0 | 0.993 | 8510 |
| 1.0 | B2: G-EDF+EDFNet | 96.27 ± 0.60 | 3865.1 | 7505.0 | 0.988 | 7263 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 9619.7 | 12069.6 | 0.994 | 13259 |
| 1.0 | B5: Static-CAE | 99.00 ± 0.42 | 4140.7 | 7755.7 | 0.993 | 12129 |
| 1.0 | P1-Core (a=0) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 17485 |
| 1.0 | P1-Backlog (a=0.5) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 16856 |
| 1.0 | P1-Backlog (a=1.0) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 16525 |
| 1.0 | P2-Hybrid | 96.33 ± 0.65 | 3866.0 | 7507.4 | 0.989 | 15713 |
| 1.0 | P3-TimeHybrid | 97.53 ± 0.60 | 3870.5 | 7572.2 | 0.993 | 15182 |
| 3.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30107.7 | 34002.0 | 0.998 | 7572 |
| 3.0 | B2: G-EDF+EDFNet | 98.00 ± 0.38 | 16864.1 | 32237.0 | 0.997 | 6969 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 34469.9 | 37942.1 | 0.998 | 13433 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 19225.9 | 33647.9 | 0.998 | 11990 |
| 3.0 | P1-Core (a=0) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 16613 |
| 3.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 16890 |
| 3.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 16122 |
| 3.0 | P2-Hybrid | 98.33 ± 0.50 | 16867.1 | 32237.0 | 0.997 | 17263 |
| 3.0 | P3-TimeHybrid | 98.07 ± 0.41 | 16864.8 | 32237.0 | 0.997 | 16238 |
| 5.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 53649.9 | 59999.6 | 0.999 | 7179 |
| 5.0 | B2: G-EDF+EDFNet | 98.13 ± 0.44 | 29725.5 | 56835.1 | 0.999 | 6703 |
| 5.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 59286.3 | 63932.6 | 0.999 | 12228 |
| 5.0 | B5: Static-CAE | 100.00 ± 0.00 | 35931.5 | 59661.8 | 0.999 | 11636 |
| 5.0 | P1-Core (a=0) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 15423 |
| 5.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 15487 |
| 5.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 15498 |
| 5.0 | P2-Hybrid | 98.20 ± 0.46 | 29726.4 | 56835.1 | 0.999 | 15168 |
| 5.0 | P3-TimeHybrid | 98.13 ± 0.44 | 29725.5 | 56835.1 | 0.999 | 15098 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `target_ccr=0.1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=1.0`: -0.27 pp ± 0.24 pp (wins=4, ties=21, losses=0, p=0.05878)
- `target_ccr=3.0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=5.0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `target_ccr=0.1`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)
- `target_ccr=1.0`: +0.07 pp ± 0.13 pp (wins=0, ties=24, losses=1, p=0.3173)
- `target_ccr=3.0`: +0.33 pp ± 0.27 pp (wins=0, ties=20, losses=5, p=0.02535)
- `target_ccr=5.0`: +0.07 pp ± 0.13 pp (wins=0, ties=24, losses=1, p=0.3173)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `target_ccr=0.1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=1.0`: -2.40 pp ± 0.54 pp (wins=21, ties=4, losses=0, p=5.461e-05)
- `target_ccr=3.0`: -1.67 pp ± 0.50 pp (wins=18, ties=7, losses=0, p=0.0001173)
- `target_ccr=5.0`: -1.80 pp ± 0.46 pp (wins=20, ties=5, losses=0, p=4.667e-05)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `target_ccr=0.1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=1.0`: -1.20 pp ± 0.55 pp (wins=12, ties=13, losses=0, p=0.002106)
- `target_ccr=3.0`: -1.93 pp ± 0.41 pp (wins=22, ties=3, losses=0, p=1.832e-05)
- `target_ccr=5.0`: -1.87 pp ± 0.44 pp (wins=21, ties=4, losses=0, p=2.928e-05)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `target_ccr=0.1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=1.0`: +1.20 pp ± 0.61 pp (wins=0, ties=14, losses=11, p=0.003222)
- `target_ccr=3.0`: -0.27 pp ± 0.24 pp (wins=4, ties=21, losses=0, p=0.0455)
- `target_ccr=5.0`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)

## B_Utilization (varying `target_u`)

| target_u | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.4 | B1: G-EDF+FIFO | 97.53 ± 0.54 | 7462.8 | 10643.2 | 0.995 | 6275 |
| 0.4 | B2: G-EDF+EDFNet | 95.87 ± 0.63 | 4314.8 | 8396.8 | 0.993 | 5848 |
| 0.4 | B3: CPF+CPNet | 99.27 ± 0.38 | 12887.1 | 17878.2 | 0.995 | 11543 |
| 0.4 | B5: Static-CAE | 97.53 ± 0.54 | 4514.8 | 8573.6 | 0.995 | 10684 |
| 0.4 | P1-Core (a=0) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 14761 |
| 0.4 | P1-Backlog (a=0.5) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 14302 |
| 0.4 | P1-Backlog (a=1.0) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 13898 |
| 0.4 | P2-Hybrid | 96.00 ± 0.75 | 4315.1 | 8396.7 | 0.994 | 13754 |
| 0.4 | P3-TimeHybrid | 96.60 ± 0.74 | 4317.6 | 8396.7 | 0.995 | 13924 |
| 0.7 | B1: G-EDF+FIFO | 99.07 ± 0.38 | 11592.3 | 14370.8 | 0.996 | 6978 |
| 0.7 | B2: G-EDF+EDFNet | 96.60 ± 0.44 | 6584.3 | 12716.4 | 0.993 | 6548 |
| 0.7 | B3: CPF+CPNet | 100.00 ± 0.00 | 15306.8 | 18421.4 | 0.996 | 12047 |
| 0.7 | B5: Static-CAE | 99.67 ± 0.33 | 7077.0 | 13138.3 | 0.996 | 11088 |
| 0.7 | P1-Core (a=0) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 15791 |
| 0.7 | P1-Backlog (a=0.5) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 15447 |
| 0.7 | P1-Backlog (a=1.0) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 14853 |
| 0.7 | P2-Hybrid | 96.73 ± 0.44 | 6585.2 | 12716.4 | 0.994 | 14893 |
| 0.7 | P3-TimeHybrid | 96.93 ± 0.45 | 6587.6 | 12716.4 | 0.995 | 15146 |
| 0.95 | B1: G-EDF+FIFO | 99.93 ± 0.13 | 13076.8 | 15355.5 | 0.996 | 6990 |
| 0.95 | B2: G-EDF+EDFNet | 97.47 ± 0.50 | 7380.5 | 14216.2 | 0.992 | 6733 |
| 0.95 | B3: CPF+CPNet | 100.00 ± 0.00 | 16115.6 | 18591.5 | 0.996 | 11891 |
| 0.95 | B5: Static-CAE | 99.93 ± 0.13 | 8110.8 | 14740.5 | 0.996 | 10551 |
| 0.95 | P1-Core (a=0) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 14950 |
| 0.95 | P1-Backlog (a=0.5) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 14122 |
| 0.95 | P1-Backlog (a=1.0) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 14825 |
| 0.95 | P2-Hybrid | 97.33 ± 0.57 | 7382.3 | 14216.2 | 0.994 | 15123 |
| 0.95 | P3-TimeHybrid | 97.67 ± 0.46 | 7384.3 | 14216.2 | 0.995 | 14628 |
| 1.15 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 13813.1 | 15856.9 | 0.996 | 9176 |
| 1.15 | B2: G-EDF+EDFNet | 97.67 ± 0.53 | 7762.6 | 14945.7 | 0.992 | 7178 |
| 1.15 | B3: CPF+CPNet | 100.00 ± 0.00 | 16509.5 | 18698.8 | 0.996 | 12688 |
| 1.15 | B5: Static-CAE | 100.00 ± 0.00 | 8678.5 | 15518.9 | 0.996 | 11212 |
| 1.15 | P1-Core (a=0) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 16485 |
| 1.15 | P1-Backlog (a=0.5) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 15586 |
| 1.15 | P1-Backlog (a=1.0) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 15649 |
| 1.15 | P2-Hybrid | 97.73 ± 0.53 | 7764.3 | 14945.7 | 0.995 | 16022 |
| 1.15 | P3-TimeHybrid | 97.80 ± 0.41 | 7767.0 | 14945.7 | 0.995 | 15633 |
| 1.3 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14223.2 | 16201.8 | 0.996 | 7571 |
| 1.3 | B2: G-EDF+EDFNet | 97.53 ± 0.54 | 7970.7 | 15329.2 | 0.992 | 7642 |
| 1.3 | B3: CPF+CPNet | 100.00 ± 0.00 | 16725.3 | 18758.6 | 0.996 | 13123 |
| 1.3 | B5: Static-CAE | 100.00 ± 0.00 | 9020.9 | 15947.8 | 0.996 | 11933 |
| 1.3 | P1-Core (a=0) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 18231 |
| 1.3 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 16103 |
| 1.3 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 16342 |
| 1.3 | P2-Hybrid | 97.67 ± 0.53 | 7972.6 | 15329.2 | 0.994 | 16108 |
| 1.3 | P3-TimeHybrid | 97.87 ± 0.40 | 7974.5 | 15329.2 | 0.996 | 15814 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `target_u=0.4`: -0.27 pp ± 0.31 pp (wins=3, ties=22, losses=0, p=0.1025)
- `target_u=0.7`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)
- `target_u=0.95`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)
- `target_u=1.15`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)
- `target_u=1.3`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `target_u=0.4`: +0.13 pp ± 0.26 pp (wins=1, ties=21, losses=3, p=0.5775)
- `target_u=0.7`: +0.13 pp ± 0.26 pp (wins=0, ties=24, losses=1, p=0.3173)
- `target_u=0.95`: -0.13 pp ± 0.26 pp (wins=3, ties=21, losses=1, p=0.1936)
- `target_u=1.15`: +0.07 pp ± 0.13 pp (wins=0, ties=24, losses=1, p=0.3173)
- `target_u=1.3`: +0.13 pp ± 0.18 pp (wins=0, ties=23, losses=2, p=0.1573)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `target_u=0.4`: -1.27 pp ± 0.51 pp (wins=14, ties=11, losses=0, p=0.000915)
- `target_u=0.7`: -2.80 pp ± 0.45 pp (wins=24, ties=1, losses=0, p=1.331e-05)
- `target_u=0.95`: -2.53 pp ± 0.57 pp (wins=23, ties=2, losses=0, p=2.093e-05)
- `target_u=1.15`: -2.20 pp ± 0.56 pp (wins=21, ties=4, losses=0, p=3.952e-05)
- `target_u=1.3`: -2.33 pp ± 0.53 pp (wins=22, ties=3, losses=0, p=2.641e-05)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `target_u=0.4`: -0.67 pp ± 0.33 pp (wins=10, ties=15, losses=0, p=0.004562)
- `target_u=0.7`: -2.60 pp ± 0.43 pp (wins=25, ties=0, losses=0, p=1.008e-05)
- `target_u=0.95`: -2.20 pp ± 0.49 pp (wins=22, ties=3, losses=0, p=2.644e-05)
- `target_u=1.15`: -2.13 pp ± 0.44 pp (wins=22, ties=3, losses=0, p=2.289e-05)
- `target_u=1.3`: -2.13 pp ± 0.40 pp (wins=23, ties=2, losses=0, p=1.398e-05)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `target_u=0.4`: +0.60 pp ± 0.42 pp (wins=0, ties=18, losses=7, p=0.01715)
- `target_u=0.7`: +0.20 pp ± 0.34 pp (wins=2, ties=18, losses=5, p=0.2059)
- `target_u=0.95`: +0.33 pp ± 0.33 pp (wins=1, ties=18, losses=6, p=0.07279)
- `target_u=1.15`: +0.07 pp ± 0.35 pp (wins=3, ties=18, losses=4, p=0.4903)
- `target_u=1.3`: +0.20 pp ± 0.29 pp (wins=1, ties=20, losses=4, p=0.2207)

## C_Asymmetry (varying `branch_asymmetry`)

| branch_asymmetry | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 1.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 11863.7 | 14208.0 | 0.995 | 6868 |
| 1.0 | B2: G-EDF+EDFNet | 98.67 ± 0.27 | 7111.8 | 13549.5 | 0.995 | 6335 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 15147.4 | 16948.3 | 0.996 | 11724 |
| 1.0 | B5: Static-CAE | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 10948 |
| 1.0 | P1-Core (a=0) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 15068 |
| 1.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 14496 |
| 1.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 16488 |
| 1.0 | P2-Hybrid | 98.67 ± 0.27 | 7113.0 | 13549.5 | 0.995 | 15610 |
| 1.0 | P3-TimeHybrid | 99.20 ± 0.33 | 7120.6 | 13549.5 | 0.995 | 16109 |
| 3.0 | B1: G-EDF+FIFO | 99.87 ± 0.18 | 11314.6 | 13451.9 | 0.995 | 7443 |
| 3.0 | B2: G-EDF+EDFNet | 97.47 ± 0.33 | 6482.6 | 12460.7 | 0.993 | 6821 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 13911.0 | 16345.4 | 0.996 | 13389 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 6988.6 | 12853.6 | 0.995 | 11330 |
| 3.0 | P1-Core (a=0) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 15805 |
| 3.0 | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 15071 |
| 3.0 | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 15480 |
| 3.0 | P2-Hybrid | 97.40 ± 0.33 | 6483.8 | 12460.7 | 0.994 | 16496 |
| 3.0 | P3-TimeHybrid | 97.87 ± 0.35 | 6489.4 | 12460.7 | 0.995 | 15499 |
| 10.0 | B1: G-EDF+FIFO | 99.13 ± 0.33 | 16568.9 | 19930.4 | 0.997 | 7792 |
| 10.0 | B2: G-EDF+EDFNet | 97.00 ± 0.71 | 9259.1 | 17873.9 | 0.991 | 6626 |
| 10.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 21083.5 | 24799.6 | 0.997 | 11427 |
| 10.0 | B5: Static-CAE | 99.93 ± 0.13 | 10219.8 | 18610.8 | 0.997 | 10531 |
| 10.0 | P1-Core (a=0) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 15036 |
| 10.0 | P1-Backlog (a=0.5) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 15159 |
| 10.0 | P1-Backlog (a=1.0) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 15307 |
| 10.0 | P2-Hybrid | 96.93 ± 0.70 | 9260.4 | 17873.9 | 0.993 | 15137 |
| 10.0 | P3-TimeHybrid | 97.07 ± 0.71 | 9261.2 | 17873.9 | 0.994 | 14917 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `branch_asymmetry=1.0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `branch_asymmetry=3.0`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `branch_asymmetry=10.0`: -0.33 pp ± 0.38 pp (wins=3, ties=22, losses=0, p=0.1025)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `branch_asymmetry=1.0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `branch_asymmetry=3.0`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)
- `branch_asymmetry=10.0`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `branch_asymmetry=1.0`: -1.33 pp ± 0.27 pp (wins=20, ties=5, losses=0, p=7.744e-06)
- `branch_asymmetry=3.0`: -2.40 pp ± 0.33 pp (wins=25, ties=0, losses=0, p=8.084e-06)
- `branch_asymmetry=10.0`: -2.67 pp ± 0.60 pp (wins=23, ties=2, losses=0, p=2.246e-05)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `branch_asymmetry=1.0`: -0.80 pp ± 0.33 pp (wins=12, ties=13, losses=0, p=0.000532)
- `branch_asymmetry=3.0`: -1.93 pp ± 0.31 pp (wins=24, ties=1, losses=0, p=8.648e-06)
- `branch_asymmetry=10.0`: -2.53 pp ± 0.60 pp (wins=23, ties=2, losses=0, p=2.167e-05)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `branch_asymmetry=1.0`: +0.53 pp ± 0.31 pp (wins=0, ties=17, losses=8, p=0.004678)
- `branch_asymmetry=3.0`: +0.47 pp ± 0.30 pp (wins=0, ties=18, losses=7, p=0.01141)
- `branch_asymmetry=10.0`: +0.13 pp ± 0.18 pp (wins=0, ties=23, losses=2, p=0.1573)

## D_Cores (varying `num_cores`)

| num_cores | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 97.67 ± 0.46 | 8017.8 | 11229.6 | 0.995 | 5789 |
| 2 | B2: G-EDF+EDFNet | 96.07 ± 0.62 | 4626.4 | 8981.0 | 0.993 | 5466 |
| 2 | B3: CPF+CPNet | 99.67 ± 0.27 | 13273.4 | 18001.4 | 0.996 | 10627 |
| 2 | B5: Static-CAE | 97.80 ± 0.45 | 4852.6 | 9201.6 | 0.995 | 9161 |
| 2 | P1-Core (a=0) | 97.53 ± 0.57 | 4805.4 | 9158.5 | 0.995 | 13409 |
| 2 | P1-Backlog (a=0.5) | 97.60 ± 0.57 | 4805.4 | 9158.5 | 0.995 | 13493 |
| 2 | P1-Backlog (a=1.0) | 97.60 ± 0.57 | 4805.5 | 9158.5 | 0.995 | 13003 |
| 2 | P2-Hybrid | 96.07 ± 0.65 | 4626.2 | 8980.4 | 0.994 | 13651 |
| 2 | P3-TimeHybrid | 96.93 ± 0.64 | 4628.8 | 8980.4 | 0.995 | 13728 |
| 4 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 6660 |
| 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 6409 |
| 4 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 11105 |
| 4 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 10041 |
| 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 14392 |
| 4 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 14219 |
| 4 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 14418 |
| 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 13977 |
| 4 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 13921 |
| 8 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14969.1 | 16883.3 | 0.996 | 7471 |
| 8 | B2: G-EDF+EDFNet | 97.40 ± 0.43 | 8340.0 | 16027.5 | 0.992 | 6812 |
| 8 | B3: CPF+CPNet | 100.00 ± 0.00 | 17114.8 | 18873.9 | 0.996 | 11895 |
| 8 | B5: Static-CAE | 100.00 ± 0.00 | 9753.0 | 16727.8 | 0.996 | 11376 |
| 8 | P1-Core (a=0) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 14748 |
| 8 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 14725 |
| 8 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 14649 |
| 8 | P2-Hybrid | 97.47 ± 0.43 | 8341.7 | 16027.5 | 0.994 | 14631 |
| 8 | P3-TimeHybrid | 97.80 ± 0.49 | 8344.0 | 16027.5 | 0.996 | 14683 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `num_cores=2`: -0.27 pp ± 0.24 pp (wins=4, ties=21, losses=0, p=0.05878)
- `num_cores=4`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `num_cores=8`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `num_cores=2`: +0.00 pp ± 0.19 pp (wins=1, ties=23, losses=1, p=0.6547)
- `num_cores=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `num_cores=8`: +0.07 pp ± 0.13 pp (wins=0, ties=24, losses=1, p=0.3173)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `num_cores=2`: -1.47 pp ± 0.51 pp (wins=17, ties=8, losses=0, p=0.0002558)
- `num_cores=4`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)
- `num_cores=8`: -2.53 pp ± 0.43 pp (wins=24, ties=1, losses=0, p=1.078e-05)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `num_cores=2`: -0.60 pp ± 0.32 pp (wins=9, ties=16, losses=0, p=0.005888)
- `num_cores=4`: -2.33 pp ± 0.42 pp (wins=24, ties=1, losses=0, p=1.283e-05)
- `num_cores=8`: -2.20 pp ± 0.49 pp (wins=22, ties=3, losses=0, p=2.428e-05)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `num_cores=2`: +0.87 pp ± 0.47 pp (wins=0, ties=15, losses=10, p=0.004836)
- `num_cores=4`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)
- `num_cores=8`: +0.33 pp ± 0.42 pp (wins=1, ties=20, losses=4, p=0.129)

## E_Topology (varying `correlated`)

| correlated | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 96.40 ± 1.17 | 3679.8 | 5139.7 | 0.991 | 2671 |
| 0 | B2: G-EDF+EDFNet | 94.13 ± 1.40 | 2470.7 | 4953.6 | 0.987 | 2383 |
| 0 | B3: CPF+CPNet | 98.87 ± 0.62 | 5030.1 | 7243.3 | 0.992 | 5500 |
| 0 | B5: Static-CAE | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 5326 |
| 0 | P1-Core (a=0) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 8003 |
| 0 | P1-Backlog (a=0.5) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 7676 |
| 0 | P1-Backlog (a=1.0) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 8345 |
| 0 | P2-Hybrid | 94.73 ± 1.33 | 2472.2 | 4965.2 | 0.988 | 8260 |
| 0 | P3-TimeHybrid | 96.60 ± 1.23 | 2476.3 | 4998.2 | 0.990 | 8436 |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 6826 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 6048 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 11197 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 10084 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 14054 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 13973 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 13764 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 13760 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 13880 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `correlated=0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `correlated=1`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `correlated=0`: +0.60 pp ± 0.59 pp (wins=2, ties=16, losses=7, p=0.09573)
- `correlated=1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `correlated=0`: -3.13 pp ± 0.83 pp (wins=23, ties=2, losses=0, p=2.422e-05)
- `correlated=1`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `correlated=0`: -1.27 pp ± 0.60 pp (wins=13, ties=12, losses=0, p=0.001303)
- `correlated=1`: -2.33 pp ± 0.42 pp (wins=24, ties=1, losses=0, p=1.283e-05)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `correlated=0`: +1.87 pp ± 0.81 pp (wins=0, ties=11, losses=14, p=0.0009535)
- `correlated=1`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)

## F_ModerateCCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.25 | B1: G-EDF+FIFO | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 4025 |
| 0.25 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.595 | 3915 |
| 0.25 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 7646 |
| 0.25 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 7592 |
| 0.25 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 10618 |
| 0.25 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 10449 |
| 0.25 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 10409 |
| 0.25 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 10721 |
| 0.25 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 10759 |
| 0.4 | B1: G-EDF+FIFO | 29.60 ± 8.95 | 40.2 | 137.9 | 0.924 | 4460 |
| 0.4 | B2: G-EDF+EDFNet | 12.00 ± 6.45 | 11.1 | 43.3 | 0.919 | 4577 |
| 0.4 | B3: CPF+CPNet | 41.00 ± 7.01 | 402.1 | 1680.4 | 0.932 | 8525 |
| 0.4 | B5: Static-CAE | 11.13 ± 6.99 | 9.7 | 35.4 | 0.928 | 8234 |
| 0.4 | P1-Core (a=0) | 10.33 ± 6.95 | 9.0 | 32.4 | 0.927 | 12080 |
| 0.4 | P1-Backlog (a=0.5) | 10.33 ± 6.95 | 9.0 | 32.8 | 0.927 | 12362 |
| 0.4 | P1-Backlog (a=1.0) | 10.33 ± 6.95 | 9.0 | 32.8 | 0.927 | 11496 |
| 0.4 | P2-Hybrid | 11.53 ± 6.29 | 10.9 | 41.4 | 0.920 | 12121 |
| 0.4 | P3-TimeHybrid | 10.33 ± 6.95 | 9.0 | 32.4 | 0.927 | 13773 |
| 0.55 | B1: G-EDF+FIFO | 91.73 ± 1.57 | 1331.8 | 2258.5 | 0.982 | 5083 |
| 0.55 | B2: G-EDF+EDFNet | 84.67 ± 2.65 | 698.5 | 1516.4 | 0.969 | 4873 |
| 0.55 | B3: CPF+CPNet | 97.60 ± 0.87 | 3586.5 | 5985.9 | 0.983 | 9908 |
| 0.55 | B5: Static-CAE | 88.47 ± 2.33 | 747.6 | 1573.9 | 0.979 | 8700 |
| 0.55 | P1-Core (a=0) | 87.60 ± 2.61 | 733.4 | 1561.9 | 0.979 | 12920 |
| 0.55 | P1-Backlog (a=0.5) | 87.60 ± 2.61 | 733.4 | 1561.9 | 0.979 | 12457 |
| 0.55 | P1-Backlog (a=1.0) | 87.60 ± 2.61 | 733.5 | 1561.9 | 0.979 | 12318 |
| 0.55 | P2-Hybrid | 84.60 ± 2.60 | 698.4 | 1516.8 | 0.970 | 12125 |
| 0.55 | P3-TimeHybrid | 87.60 ± 2.61 | 704.8 | 1561.2 | 0.980 | 12487 |
| 0.7 | B1: G-EDF+FIFO | 95.80 ± 0.82 | 2964.6 | 4396.8 | 0.988 | 5510 |
| 0.7 | B2: G-EDF+EDFNet | 90.73 ± 1.32 | 1638.3 | 3346.4 | 0.979 | 5525 |
| 0.7 | B3: CPF+CPNet | 99.13 ± 0.43 | 5530.8 | 8001.9 | 0.989 | 10241 |
| 0.7 | B5: Static-CAE | 94.13 ± 1.21 | 1743.4 | 3466.3 | 0.987 | 8894 |
| 0.7 | P1-Core (a=0) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 12543 |
| 0.7 | P1-Backlog (a=0.5) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 12548 |
| 0.7 | P1-Backlog (a=1.0) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 12380 |
| 0.7 | P2-Hybrid | 90.80 ± 1.34 | 1638.0 | 3350.4 | 0.980 | 12522 |
| 0.7 | P3-TimeHybrid | 92.00 ± 1.16 | 1641.7 | 3451.5 | 0.987 | 12845 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `target_ccr=0.25`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.4`: -0.80 pp ± 0.63 pp (wins=7, ties=17, losses=1, p=0.0233)
- `target_ccr=0.55`: -0.87 pp ± 0.63 pp (wins=7, ties=18, losses=0, p=0.01755)
- `target_ccr=0.7`: -1.13 pp ± 0.65 pp (wins=11, ties=14, losses=0, p=0.003161)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `target_ccr=0.25`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.4`: -0.47 pp ± 0.72 pp (wins=6, ties=15, losses=4, p=0.2826)
- `target_ccr=0.55`: -0.07 pp ± 0.23 pp (wins=2, ties=22, losses=1, p=0.2763)
- `target_ccr=0.7`: +0.07 pp ± 0.13 pp (wins=0, ties=24, losses=1, p=0.3173)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `target_ccr=0.25`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.4`: +1.20 pp ± 1.39 pp (wins=6, ties=8, losses=11, p=0.09222)
- `target_ccr=0.55`: -3.00 pp ± 0.98 pp (wins=21, ties=4, losses=0, p=5.753e-05)
- `target_ccr=0.7`: -2.20 pp ± 0.70 pp (wins=21, ties=3, losses=1, p=0.0001212)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `target_ccr=0.25`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.55`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.7`: -1.00 pp ± 0.53 pp (wins=11, ties=14, losses=0, p=0.003176)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `target_ccr=0.25`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `target_ccr=0.4`: -1.20 pp ± 1.39 pp (wins=11, ties=8, losses=6, p=0.09222)
- `target_ccr=0.55`: +3.00 pp ± 0.98 pp (wins=0, ties=4, losses=21, p=5.753e-05)
- `target_ccr=0.7`: +1.20 pp ± 0.72 pp (wins=2, ties=10, losses=13, p=0.008629)

## G_Locality (varying `comm_mode`)

| comm_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| AlwaysNetwork | B1: G-EDF+FIFO | 99.53 ± 0.30 | 12584.5 | 15051.6 | 0.996 | 6685 |
| AlwaysNetwork | B2: G-EDF+EDFNet | 97.60 ± 0.57 | 7121.7 | 13749.7 | 0.992 | 6115 |
| AlwaysNetwork | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.3 | 18529.8 | 0.996 | 11061 |
| AlwaysNetwork | B5: Static-CAE | 99.93 ± 0.13 | 7761.9 | 14217.1 | 0.996 | 9888 |
| AlwaysNetwork | P1-Core (a=0) | 99.80 ± 0.22 | 7662.1 | 14191.0 | 0.996 | 14232 |
| AlwaysNetwork | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 7662.3 | 14191.0 | 0.996 | 13797 |
| AlwaysNetwork | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 7662.8 | 14191.0 | 0.996 | 13889 |
| AlwaysNetwork | P2-Hybrid | 97.60 ± 0.57 | 7123.2 | 13749.7 | 0.994 | 13636 |
| AlwaysNetwork | P3-TimeHybrid | 97.60 ± 0.54 | 7125.1 | 13749.7 | 0.995 | 13726 |
| LocalityAware | B1: G-EDF+FIFO | 79.40 ± 1.25 | 604.2 | 1266.0 | 0.982 | 3945 |
| LocalityAware | B2: G-EDF+EDFNet | 68.00 ± 1.47 | 326.0 | 846.0 | 0.979 | 3921 |
| LocalityAware | B3: CPF+CPNet | 66.20 ± 1.80 | 1414.5 | 4498.6 | 0.984 | 7647 |
| LocalityAware | B5: Static-CAE | 69.40 ± 1.48 | 339.9 | 862.1 | 0.980 | 7130 |
| LocalityAware | P1-Core (a=0) | 69.40 ± 1.48 | 339.9 | 862.1 | 0.980 | 10706 |
| LocalityAware | P1-Backlog (a=0.5) | 69.47 ± 1.47 | 340.2 | 862.1 | 0.980 | 10891 |
| LocalityAware | P1-Backlog (a=1.0) | 69.93 ± 1.65 | 340.9 | 862.1 | 0.980 | 11050 |
| LocalityAware | P2-Hybrid | 68.07 ± 1.46 | 326.2 | 847.4 | 0.980 | 10774 |
| LocalityAware | P3-TimeHybrid | 68.40 ± 1.38 | 326.8 | 858.7 | 0.980 | 10926 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)
- `comm_mode=LocalityAware`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `comm_mode=LocalityAware`: +0.07 pp ± 0.23 pp (wins=1, ties=22, losses=2, p=0.4142)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: -2.20 pp ± 0.56 pp (wins=21, ties=4, losses=0, p=4.435e-05)
- `comm_mode=LocalityAware`: -1.33 pp ± 0.82 pp (wins=15, ties=6, losses=4, p=0.00743)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: -2.20 pp ± 0.49 pp (wins=22, ties=3, losses=0, p=2.634e-05)
- `comm_mode=LocalityAware`: -1.00 pp ± 0.57 pp (wins=12, ties=12, losses=1, p=0.004402)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: -0.00 pp ± 0.27 pp (wins=2, ties=21, losses=2, p=0.8539)
- `comm_mode=LocalityAware`: +0.33 pp ± 0.60 pp (wins=5, ties=13, losses=7, p=0.2174)

## H_Channels (varying `num_channels`)

| num_channels | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 6068 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 5818 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 10522 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 9637 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 13245 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 13204 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 12773 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 13518 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 13154 |
| 2 | B1: G-EDF+FIFO | 97.07 ± 0.74 | 3780.3 | 5348.0 | 0.986 | 5451 |
| 2 | B2: G-EDF+EDFNet | 92.20 ± 0.82 | 2119.6 | 4278.7 | 0.970 | 5422 |
| 2 | B3: CPF+CPNet | 99.60 ± 0.34 | 6338.1 | 8702.7 | 0.989 | 10095 |
| 2 | B5: Static-CAE | 96.67 ± 0.94 | 2321.4 | 4409.3 | 0.986 | 9409 |
| 2 | P1-Core (a=0) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 13056 |
| 2 | P1-Backlog (a=0.5) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 12252 |
| 2 | P1-Backlog (a=1.0) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 12379 |
| 2 | P2-Hybrid | 91.93 ± 0.94 | 2120.1 | 4319.7 | 0.979 | 12439 |
| 2 | P3-TimeHybrid | 94.07 ± 1.07 | 2123.0 | 4388.4 | 0.985 | 12580 |
| 4 | B1: G-EDF+FIFO | 22.33 ± 7.61 | 28.3 | 117.3 | 0.886 | 3829 |
| 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 61.6 | 0.881 | 3763 |
| 4 | B3: CPF+CPNet | 29.33 ± 8.00 | 280.8 | 1243.2 | 0.896 | 7038 |
| 4 | B5: Static-CAE | 5.80 ± 5.45 | 5.0 | 18.4 | 0.892 | 6784 |
| 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 15.3 | 0.893 | 10044 |
| 4 | P1-Backlog (a=0.5) | 5.07 ± 5.28 | 4.1 | 15.5 | 0.893 | 9976 |
| 4 | P1-Backlog (a=1.0) | 5.27 ± 5.26 | 4.3 | 15.6 | 0.893 | 10385 |
| 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 17.2 | 0.893 | 10393 |
| 4 | P3-TimeHybrid | 5.13 ± 5.27 | 4.1 | 15.3 | 0.893 | 10802 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `num_channels=1`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `num_channels=2`: -0.87 pp ± 0.54 pp (wins=9, ties=16, losses=0, p=0.00711)
- `num_channels=4`: -0.67 pp ± 0.82 pp (wins=6, ties=16, losses=3, p=0.05758)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `num_channels=1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `num_channels=2`: -0.27 pp ± 0.52 pp (wins=8, ties=12, losses=5, p=0.2308)
- `num_channels=4`: -7.67 pp ± 2.67 pp (wins=21, ties=3, losses=1, p=9.033e-05)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `num_channels=1`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)
- `num_channels=2`: -3.87 pp ± 0.52 pp (wins=25, ties=0, losses=0, p=1.095e-05)
- `num_channels=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `num_channels=1`: -2.33 pp ± 0.42 pp (wins=24, ties=1, losses=0, p=1.283e-05)
- `num_channels=2`: -1.73 pp ± 0.69 pp (wins=14, ties=11, losses=0, p=0.0009424)
- `num_channels=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `num_channels=1`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)
- `num_channels=2`: +2.13 pp ± 0.67 pp (wins=1, ties=5, losses=19, p=0.0001018)
- `num_channels=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

## I_Preemption (varying `exec_mode`)

| exec_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| NonPreemptive | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 3785 |
| NonPreemptive | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 3569 |
| NonPreemptive | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 7452 |
| NonPreemptive | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 6432 |
| NonPreemptive | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 9237 |
| NonPreemptive | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 9691 |
| NonPreemptive | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 9467 |
| NonPreemptive | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 9541 |
| NonPreemptive | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 9414 |
| Preemptive | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 380.1 | 0.949 | 3994 |
| Preemptive | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 206.8 | 0.940 | 3998 |
| Preemptive | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 2722.5 | 0.959 | 7890 |
| Preemptive | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 182.8 | 0.952 | 7272 |
| Preemptive | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 10799 |
| Preemptive | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 10353 |
| Preemptive | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 10355 |
| Preemptive | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 202.0 | 0.941 | 10969 |
| Preemptive | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 10742 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `exec_mode=Preemptive`: -1.27 pp ± 0.76 pp (wins=14, ties=9, losses=2, p=0.005438)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: -0.40 pp ± 0.85 pp (wins=8, ties=12, losses=5, p=0.4001)
- `exec_mode=Preemptive`: -0.13 pp ± 1.21 pp (wins=8, ties=10, losses=7, p=0.887)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: -1.93 pp ± 1.96 pp (wins=13, ties=4, losses=8, p=0.1301)
- `exec_mode=Preemptive`: -1.67 pp ± 1.98 pp (wins=13, ties=2, losses=10, p=0.2012)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `exec_mode=Preemptive`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)
- `exec_mode=Preemptive`: +1.67 pp ± 1.98 pp (wins=10, ties=2, losses=13, p=0.2012)

## J_CtxSwitch (varying `ctx_switch_us`)

| ctx_switch_us | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 380.1 | 0.949 | 3701 |
| 0 | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 206.8 | 0.940 | 3561 |
| 0 | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 2722.5 | 0.959 | 7062 |
| 0 | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 182.8 | 0.952 | 6347 |
| 0 | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 9158 |
| 0 | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 9198 |
| 0 | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 9346 |
| 0 | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 202.0 | 0.941 | 9332 |
| 0 | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 9693 |
| 5 | B1: G-EDF+FIFO | 59.27 ± 9.64 | 161.7 | 381.4 | 0.949 | 5380 |
| 5 | B2: G-EDF+EDFNet | 41.07 ± 10.23 | 67.8 | 207.1 | 0.940 | 5855 |
| 5 | B3: CPF+CPNet | 63.87 ± 6.63 | 884.4 | 2688.6 | 0.959 | 10189 |
| 5 | B5: Static-CAE | 43.87 ± 11.42 | 68.6 | 183.0 | 0.952 | 9727 |
| 5 | P1-Core (a=0) | 42.67 ± 11.57 | 66.0 | 180.7 | 0.952 | 13607 |
| 5 | P1-Backlog (a=0.5) | 42.73 ± 11.55 | 66.0 | 181.0 | 0.952 | 12662 |
| 5 | P1-Backlog (a=1.0) | 42.73 ± 11.55 | 66.1 | 181.0 | 0.952 | 12493 |
| 5 | P2-Hybrid | 40.80 ± 10.52 | 67.2 | 201.6 | 0.941 | 13100 |
| 5 | P3-TimeHybrid | 42.67 ± 11.57 | 66.0 | 180.7 | 0.952 | 13204 |
| 15 | B1: G-EDF+FIFO | 59.33 ± 9.81 | 162.1 | 384.6 | 0.949 | 6013 |
| 15 | B2: G-EDF+EDFNet | 42.73 ± 10.15 | 70.3 | 214.6 | 0.940 | 5700 |
| 15 | B3: CPF+CPNet | 64.53 ± 6.73 | 884.7 | 2715.4 | 0.959 | 11606 |
| 15 | B5: Static-CAE | 44.47 ± 11.40 | 69.8 | 184.5 | 0.951 | 10568 |
| 15 | P1-Core (a=0) | 43.20 ± 11.49 | 67.7 | 183.0 | 0.952 | 16377 |
| 15 | P1-Backlog (a=0.5) | 43.27 ± 11.53 | 67.7 | 183.2 | 0.952 | 15575 |
| 15 | P1-Backlog (a=1.0) | 43.33 ± 11.53 | 67.8 | 183.3 | 0.952 | 15855 |
| 15 | P2-Hybrid | 42.00 ± 10.62 | 69.0 | 208.2 | 0.941 | 15119 |
| 15 | P3-TimeHybrid | 43.20 ± 11.49 | 67.7 | 183.0 | 0.952 | 15347 |
| 30 | B1: G-EDF+FIFO | 62.20 ± 8.99 | 170.4 | 398.8 | 0.947 | 8331 |
| 30 | B2: G-EDF+EDFNet | 46.47 ± 9.83 | 76.8 | 228.7 | 0.938 | 7338 |
| 30 | B3: CPF+CPNet | 64.80 ± 6.96 | 878.8 | 2698.4 | 0.958 | 16013 |
| 30 | B5: Static-CAE | 47.00 ± 11.28 | 74.9 | 195.0 | 0.951 | 15116 |
| 30 | P1-Core (a=0) | 45.20 ± 11.45 | 71.6 | 189.4 | 0.951 | 23562 |
| 30 | P1-Backlog (a=0.5) | 45.27 ± 11.47 | 71.7 | 189.4 | 0.951 | 22333 |
| 30 | P1-Backlog (a=1.0) | 45.73 ± 11.40 | 73.4 | 193.6 | 0.951 | 22451 |
| 30 | P2-Hybrid | 46.13 ± 9.97 | 76.3 | 230.9 | 0.938 | 21531 |
| 30 | P3-TimeHybrid | 45.20 ± 11.45 | 71.6 | 189.4 | 0.951 | 23581 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `ctx_switch_us=0`: -1.27 pp ± 0.76 pp (wins=14, ties=9, losses=2, p=0.005438)
- `ctx_switch_us=5`: -1.20 pp ± 0.83 pp (wins=12, ties=10, losses=3, p=0.01583)
- `ctx_switch_us=15`: -1.27 pp ± 0.99 pp (wins=14, ties=6, losses=5, p=0.03095)
- `ctx_switch_us=30`: -1.80 pp ± 1.65 pp (wins=12, ties=6, losses=7, p=0.05066)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `ctx_switch_us=0`: -0.13 pp ± 1.21 pp (wins=8, ties=10, losses=7, p=0.887)
- `ctx_switch_us=5`: -0.27 pp ± 1.04 pp (wins=8, ties=8, losses=9, p=0.8495)
- `ctx_switch_us=15`: -0.73 pp ± 1.36 pp (wins=11, ties=5, losses=9, p=0.6272)
- `ctx_switch_us=30`: -0.33 pp ± 2.57 pp (wins=9, ties=5, losses=11, p=0.9256)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `ctx_switch_us=0`: -1.67 pp ± 1.98 pp (wins=13, ties=2, losses=10, p=0.2012)
- `ctx_switch_us=5`: -1.87 pp ± 1.90 pp (wins=13, ties=4, losses=8, p=0.159)
- `ctx_switch_us=15`: -1.20 pp ± 1.77 pp (wins=13, ties=5, losses=7, p=0.167)
- `ctx_switch_us=30`: +0.93 pp ± 2.39 pp (wins=9, ties=2, losses=14, p=0.6257)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `ctx_switch_us=0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `ctx_switch_us=5`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `ctx_switch_us=15`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `ctx_switch_us=30`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `ctx_switch_us=0`: +1.67 pp ± 1.98 pp (wins=10, ties=2, losses=13, p=0.2012)
- `ctx_switch_us=5`: +1.87 pp ± 1.90 pp (wins=8, ties=4, losses=13, p=0.159)
- `ctx_switch_us=15`: +1.20 pp ± 1.77 pp (wins=7, ties=5, losses=13, p=0.167)
- `ctx_switch_us=30`: -0.93 pp ± 2.39 pp (wins=14, ties=2, losses=9, p=0.6257)

## K_EarlyExec (varying `actual_min_ratio`)

| actual_min_ratio | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.5 | B1: G-EDF+FIFO | 51.73 ± 10.58 | 135.5 | 336.0 | 0.958 | 5140 |
| 0.5 | B2: G-EDF+EDFNet | 33.33 ± 10.08 | 49.0 | 162.2 | 0.948 | 4974 |
| 0.5 | B3: CPF+CPNet | 63.33 ± 6.35 | 877.7 | 2744.9 | 0.964 | 9779 |
| 0.5 | B5: Static-CAE | 38.53 ± 11.50 | 56.2 | 159.1 | 0.958 | 8971 |
| 0.5 | P1-Core (a=0) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 12674 |
| 0.5 | P1-Backlog (a=0.5) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 12610 |
| 0.5 | P1-Backlog (a=1.0) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 12461 |
| 0.5 | P2-Hybrid | 33.27 ± 10.10 | 49.2 | 163.3 | 0.949 | 13107 |
| 0.5 | P3-TimeHybrid | 37.00 ± 11.29 | 52.8 | 153.6 | 0.959 | 13137 |
| 0.7 | B1: G-EDF+FIFO | 55.27 ± 10.25 | 145.7 | 356.8 | 0.955 | 5513 |
| 0.7 | B2: G-EDF+EDFNet | 38.00 ± 10.28 | 57.2 | 181.9 | 0.945 | 4913 |
| 0.7 | B3: CPF+CPNet | 63.73 ± 6.18 | 899.3 | 2794.7 | 0.962 | 10740 |
| 0.7 | B5: Static-CAE | 40.87 ± 11.49 | 61.2 | 168.8 | 0.956 | 8905 |
| 0.7 | P1-Core (a=0) | 39.33 ± 11.39 | 57.9 | 164.0 | 0.956 | 12989 |
| 0.7 | P1-Backlog (a=0.5) | 39.33 ± 11.39 | 57.8 | 164.0 | 0.956 | 12998 |
| 0.7 | P1-Backlog (a=1.0) | 39.33 ± 11.39 | 57.8 | 164.0 | 0.956 | 12701 |
| 0.7 | P2-Hybrid | 36.80 ± 10.30 | 56.2 | 177.6 | 0.947 | 13761 |
| 0.7 | P3-TimeHybrid | 39.33 ± 11.39 | 57.9 | 164.0 | 0.956 | 13358 |
| 1.0 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 6752 |
| 1.0 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 5851 |
| 1.0 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 10565 |
| 1.0 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 9812 |
| 1.0 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 14204 |
| 1.0 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 14955 |
| 1.0 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 14515 |
| 1.0 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 15314 |
| 1.0 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 15352 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `actual_min_ratio=0.5`: -1.53 pp ± 0.80 pp (wins=12, ties=13, losses=0, p=0.002039)
- `actual_min_ratio=0.7`: -1.53 pp ± 0.70 pp (wins=14, ties=11, losses=0, p=0.0009259)
- `actual_min_ratio=1.0`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `actual_min_ratio=0.5`: -0.07 pp ± 0.44 pp (wins=4, ties=17, losses=4, p=0.6219)
- `actual_min_ratio=0.7`: -1.20 pp ± 1.02 pp (wins=10, ties=14, losses=1, p=0.02601)
- `actual_min_ratio=1.0`: -0.40 pp ± 0.85 pp (wins=8, ties=12, losses=5, p=0.4001)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `actual_min_ratio=0.5`: -3.73 pp ± 2.61 pp (wins=15, ties=3, losses=7, p=0.01352)
- `actual_min_ratio=0.7`: -2.53 pp ± 2.61 pp (wins=12, ties=6, losses=7, p=0.09471)
- `actual_min_ratio=1.0`: -1.93 pp ± 1.96 pp (wins=13, ties=4, losses=8, p=0.1301)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `actual_min_ratio=0.5`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `actual_min_ratio=0.7`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `actual_min_ratio=1.0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `actual_min_ratio=0.5`: +3.73 pp ± 2.61 pp (wins=7, ties=3, losses=15, p=0.01352)
- `actual_min_ratio=0.7`: +2.53 pp ± 2.61 pp (wins=7, ties=6, losses=12, p=0.09471)
- `actual_min_ratio=1.0`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)

## L_RandomCDAG (varying `rand_branches`)

| rand_branches | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 274.6 | 0.898 | 7658 |
| 2 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 72.1 | 0.898 | 7384 |
| 2 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 1078.9 | 0.903 | 28882 |
| 2 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 43.7 | 0.902 | 28716 |
| 2 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 39.4 | 0.902 | 43065 |
| 2 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 39.4 | 0.902 | 41174 |
| 2 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 39.4 | 0.902 | 42341 |
| 2 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 71.6 | 0.898 | 41821 |
| 2 | P3-TimeHybrid | 11.20 ± 6.95 | 10.1 | 39.4 | 0.902 | 41264 |
| 3 | B1: G-EDF+FIFO | 63.93 ± 8.89 | 197.6 | 549.5 | 0.949 | 7919 |
| 3 | B2: G-EDF+EDFNet | 43.40 ± 10.70 | 61.5 | 182.2 | 0.948 | 7521 |
| 3 | B3: CPF+CPNet | 53.20 ± 6.36 | 583.2 | 2461.5 | 0.959 | 17291 |
| 3 | B5: Static-CAE | 39.40 ± 11.04 | 54.5 | 148.6 | 0.956 | 17036 |
| 3 | P1-Core (a=0) | 38.93 ± 10.97 | 50.9 | 141.4 | 0.956 | 29103 |
| 3 | P1-Backlog (a=0.5) | 38.93 ± 10.97 | 50.9 | 142.1 | 0.956 | 29638 |
| 3 | P1-Backlog (a=1.0) | 38.87 ± 10.95 | 50.9 | 142.1 | 0.956 | 31803 |
| 3 | P2-Hybrid | 42.20 ± 10.43 | 60.8 | 181.3 | 0.949 | 30195 |
| 3 | P3-TimeHybrid | 38.93 ± 10.97 | 50.9 | 141.4 | 0.956 | 30041 |
| 4 | B1: G-EDF+FIFO | 63.00 ± 8.81 | 186.3 | 510.0 | 0.949 | 9391 |
| 4 | B2: G-EDF+EDFNet | 42.80 ± 10.69 | 55.3 | 170.8 | 0.948 | 8920 |
| 4 | B3: CPF+CPNet | 51.27 ± 6.25 | 527.8 | 2287.9 | 0.959 | 21260 |
| 4 | B5: Static-CAE | 38.40 ± 11.81 | 48.8 | 131.3 | 0.956 | 21236 |
| 4 | P1-Core (a=0) | 37.07 ± 11.75 | 45.2 | 124.7 | 0.957 | 38895 |
| 4 | P1-Backlog (a=0.5) | 37.13 ± 11.75 | 45.2 | 124.7 | 0.957 | 38701 |
| 4 | P1-Backlog (a=1.0) | 37.07 ± 11.73 | 45.2 | 124.7 | 0.957 | 39918 |
| 4 | P2-Hybrid | 42.27 ± 10.37 | 54.6 | 168.1 | 0.949 | 42178 |
| 4 | P3-TimeHybrid | 37.07 ± 11.75 | 45.2 | 124.7 | 0.957 | 44045 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `rand_branches=2`: -0.93 pp ± 0.66 pp (wins=9, ties=15, losses=1, p=0.02437)
- `rand_branches=3`: -0.47 pp ± 0.69 pp (wins=8, ties=13, losses=4, p=0.4081)
- `rand_branches=4`: -1.33 pp ± 0.71 pp (wins=12, ties=12, losses=1, p=0.004143)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `rand_branches=2`: -0.53 pp ± 0.92 pp (wins=10, ties=8, losses=7, p=0.4451)
- `rand_branches=3`: -1.20 pp ± 1.41 pp (wins=7, ties=14, losses=4, p=0.09967)
- `rand_branches=4`: -0.53 pp ± 0.99 pp (wins=9, ties=9, losses=7, p=0.534)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `rand_branches=2`: +5.60 pp ± 1.82 pp (wins=0, ties=3, losses=22, p=3.926e-05)
- `rand_branches=3`: +3.27 pp ± 1.95 pp (wins=5, ties=4, losses=16, p=0.005398)
- `rand_branches=4`: +5.20 pp ± 2.47 pp (wins=5, ties=3, losses=17, p=0.0008728)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `rand_branches=2`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `rand_branches=3`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `rand_branches=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `rand_branches=2`: -5.60 pp ± 1.82 pp (wins=22, ties=3, losses=0, p=3.926e-05)
- `rand_branches=3`: -3.27 pp ± 1.95 pp (wins=16, ties=4, losses=5, p=0.005398)
- `rand_branches=4`: -5.20 pp ± 2.47 pp (wins=17, ties=3, losses=5, p=0.0008728)

## O_ReleaseJitter (varying `release_jitter_max`)

| release_jitter_max | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.0 | B1: G-EDF+FIFO | 49.80 ± 8.43 | 100.7 | 290.6 | 0.947 | 4292 |
| 0.0 | B2: G-EDF+EDFNet | 30.67 ± 8.21 | 39.1 | 141.9 | 0.941 | 4332 |
| 0.0 | B3: CPF+CPNet | 57.73 ± 6.21 | 634.5 | 2298.9 | 0.956 | 8531 |
| 0.0 | B5: Static-CAE | 30.20 ± 10.06 | 38.0 | 123.8 | 0.948 | 8074 |
| 0.0 | P1-Core (a=0) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 11354 |
| 0.0 | P1-Backlog (a=0.5) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 11204 |
| 0.0 | P1-Backlog (a=1.0) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 11223 |
| 0.0 | P2-Hybrid | 29.80 ± 8.20 | 38.3 | 138.9 | 0.942 | 11765 |
| 0.0 | P3-TimeHybrid | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 11323 |
| 0.35 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 5529 |
| 0.35 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 5216 |
| 0.35 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 12094 |
| 0.35 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 9205 |
| 0.35 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 15167 |
| 0.35 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 13922 |
| 0.35 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 12872 |
| 0.35 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 13915 |
| 0.35 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 13781 |
| 0.7 | B1: G-EDF+FIFO | 59.80 ± 9.69 | 162.6 | 385.2 | 0.948 | 5151 |
| 0.7 | B2: G-EDF+EDFNet | 42.87 ± 10.48 | 69.7 | 213.2 | 0.937 | 5476 |
| 0.7 | B3: CPF+CPNet | 64.40 ± 6.59 | 873.4 | 2730.4 | 0.956 | 10709 |
| 0.7 | B5: Static-CAE | 44.00 ± 11.75 | 69.4 | 183.2 | 0.949 | 10073 |
| 0.7 | P1-Core (a=0) | 43.07 ± 11.53 | 66.8 | 180.4 | 0.949 | 14161 |
| 0.7 | P1-Backlog (a=0.5) | 43.13 ± 11.51 | 66.8 | 180.4 | 0.949 | 13566 |
| 0.7 | P1-Backlog (a=1.0) | 43.13 ± 11.51 | 66.8 | 180.4 | 0.949 | 13522 |
| 0.7 | P2-Hybrid | 42.13 ± 10.40 | 69.1 | 212.0 | 0.938 | 14201 |
| 0.7 | P3-TimeHybrid | 43.07 ± 11.53 | 66.8 | 180.4 | 0.949 | 13764 |
| 0.95 | B1: G-EDF+FIFO | 59.87 ± 9.44 | 161.3 | 374.8 | 0.946 | 5426 |
| 0.95 | B2: G-EDF+EDFNet | 42.73 ± 10.32 | 69.1 | 212.3 | 0.935 | 5210 |
| 0.95 | B3: CPF+CPNet | 64.67 ± 6.69 | 877.7 | 2703.8 | 0.955 | 10485 |
| 0.95 | B5: Static-CAE | 44.00 ± 11.75 | 70.3 | 185.5 | 0.946 | 9735 |
| 0.95 | P1-Core (a=0) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 14504 |
| 0.95 | P1-Backlog (a=0.5) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 14643 |
| 0.95 | P1-Backlog (a=1.0) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 14168 |
| 0.95 | P2-Hybrid | 42.07 ± 10.48 | 68.5 | 209.7 | 0.937 | 14446 |
| 0.95 | P3-TimeHybrid | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 13926 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `release_jitter_max=0.0`: -1.93 pp ± 0.96 pp (wins=16, ties=7, losses=2, p=0.0003514)
- `release_jitter_max=0.35`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `release_jitter_max=0.7`: -0.93 pp ± 0.60 pp (wins=11, ties=12, losses=2, p=0.01277)
- `release_jitter_max=0.95`: -1.47 pp ± 0.74 pp (wins=14, ties=10, losses=1, p=0.0007819)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `release_jitter_max=0.0`: -0.87 pp ± 0.63 pp (wins=10, ties=13, losses=2, p=0.01811)
- `release_jitter_max=0.35`: -0.40 pp ± 0.85 pp (wins=8, ties=12, losses=5, p=0.4001)
- `release_jitter_max=0.7`: -0.73 pp ± 0.87 pp (wins=9, ties=13, losses=3, p=0.1337)
- `release_jitter_max=0.95`: -0.67 pp ± 1.10 pp (wins=9, ties=7, losses=9, p=0.526)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `release_jitter_max=0.0`: +1.53 pp ± 2.61 pp (wins=10, ties=1, losses=14, p=0.1792)
- `release_jitter_max=0.35`: -1.93 pp ± 1.96 pp (wins=13, ties=4, losses=8, p=0.1301)
- `release_jitter_max=0.7`: -0.93 pp ± 2.15 pp (wins=11, ties=3, losses=11, p=0.6964)
- `release_jitter_max=0.95`: -0.47 pp ± 2.17 pp (wins=10, ties=2, losses=13, p=0.8551)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `release_jitter_max=0.0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `release_jitter_max=0.35`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `release_jitter_max=0.7`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `release_jitter_max=0.95`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `release_jitter_max=0.0`: -1.53 pp ± 2.61 pp (wins=14, ties=1, losses=10, p=0.1792)
- `release_jitter_max=0.35`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)
- `release_jitter_max=0.7`: +0.93 pp ± 2.15 pp (wins=11, ties=3, losses=11, p=0.6964)
- `release_jitter_max=0.95`: +0.47 pp ± 2.17 pp (wins=13, ties=2, losses=10, p=0.8551)

## P_Bandwidth (varying `bandwidth_bps`)

| bandwidth_bps | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 500000 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30534.3 | 34414.5 | 0.998 | 8441 |
| 500000 | B2: G-EDF+EDFNet | 99.00 ± 0.33 | 17328.0 | 32833.9 | 0.997 | 7882 |
| 500000 | B3: CPF+CPNet | 100.00 ± 0.00 | 34895.2 | 38370.0 | 0.998 | 13882 |
| 500000 | B5: Static-CAE | 100.00 ± 0.00 | 19670.4 | 34060.1 | 0.998 | 12660 |
| 500000 | P1-Core (a=0) | 100.00 ± 0.00 | 19333.7 | 34042.7 | 0.998 | 17306 |
| 500000 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 19333.7 | 34042.7 | 0.998 | 18446 |
| 500000 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 19333.7 | 34042.7 | 0.998 | 17220 |
| 500000 | P2-Hybrid | 99.27 ± 0.33 | 17331.0 | 32833.9 | 0.997 | 16857 |
| 500000 | P3-TimeHybrid | 99.13 ± 0.33 | 17328.8 | 32833.9 | 0.997 | 16672 |
| 1000000 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 8345 |
| 1000000 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 7776 |
| 1000000 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 15175 |
| 1000000 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 13715 |
| 1000000 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 17799 |
| 1000000 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 19172 |
| 1000000 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 16983 |
| 1000000 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 17654 |
| 1000000 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 17185 |
| 2000000 | B1: G-EDF+FIFO | 96.47 ± 0.71 | 3809.2 | 5401.2 | 0.990 | 8381 |
| 2000000 | B2: G-EDF+EDFNet | 91.20 ± 0.93 | 2092.1 | 4270.4 | 0.982 | 7523 |
| 2000000 | B3: CPF+CPNet | 99.67 ± 0.33 | 6352.8 | 8714.4 | 0.991 | 13645 |
| 2000000 | B5: Static-CAE | 94.33 ± 1.00 | 2234.9 | 4415.9 | 0.989 | 12585 |
| 2000000 | P1-Core (a=0) | 93.73 ± 1.14 | 2205.4 | 4399.5 | 0.989 | 17760 |
| 2000000 | P1-Backlog (a=0.5) | 93.73 ± 1.14 | 2205.4 | 4399.5 | 0.989 | 17286 |
| 2000000 | P1-Backlog (a=1.0) | 93.73 ± 1.14 | 2205.4 | 4399.5 | 0.989 | 17565 |
| 2000000 | P2-Hybrid | 91.20 ± 0.93 | 2092.4 | 4272.8 | 0.982 | 18352 |
| 2000000 | P3-TimeHybrid | 91.27 ± 1.18 | 2095.8 | 4392.7 | 0.989 | 19323 |
| 4000000 | B1: G-EDF+FIFO | 11.53 ± 7.14 | 16.7 | 61.0 | 0.934 | 6428 |
| 4000000 | B2: G-EDF+EDFNet | 2.60 ± 2.86 | 2.2 | 11.8 | 0.924 | 5907 |
| 4000000 | B3: CPF+CPNet | 37.80 ± 7.86 | 421.0 | 1729.0 | 0.943 | 11777 |
| 4000000 | B5: Static-CAE | 2.33 ± 3.20 | 2.1 | 11.0 | 0.935 | 12324 |
| 4000000 | P1-Core (a=0) | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 18163 |
| 4000000 | P1-Backlog (a=0.5) | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 16118 |
| 4000000 | P1-Backlog (a=1.0) | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 16570 |
| 4000000 | P2-Hybrid | 2.53 ± 2.79 | 2.3 | 13.2 | 0.926 | 16418 |
| 4000000 | P3-TimeHybrid | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 17164 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `bandwidth_bps=500000`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `bandwidth_bps=1000000`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `bandwidth_bps=2000000`: -0.60 pp ± 0.49 pp (wins=6, ties=19, losses=0, p=0.02728)
- `bandwidth_bps=4000000`: -0.20 pp ± 0.29 pp (wins=2, ties=23, losses=0, p=0.1797)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `bandwidth_bps=500000`: +0.27 pp ± 0.24 pp (wins=0, ties=21, losses=4, p=0.0455)
- `bandwidth_bps=1000000`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `bandwidth_bps=2000000`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `bandwidth_bps=4000000`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `bandwidth_bps=500000`: -0.73 pp ± 0.33 pp (wins=11, ties=14, losses=0, p=0.0009111)
- `bandwidth_bps=1000000`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)
- `bandwidth_bps=2000000`: -2.53 pp ± 0.57 pp (wins=22, ties=3, losses=0, p=3.772e-05)
- `bandwidth_bps=4000000`: +0.40 pp ± 0.74 pp (wins=1, ties=20, losses=4, p=0.3363)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `bandwidth_bps=500000`: -0.87 pp ± 0.33 pp (wins=13, ties=12, losses=0, p=0.0003115)
- `bandwidth_bps=1000000`: -2.33 pp ± 0.42 pp (wins=24, ties=1, losses=0, p=1.283e-05)
- `bandwidth_bps=2000000`: -2.47 pp ± 0.57 pp (wins=20, ties=5, losses=0, p=8.058e-05)
- `bandwidth_bps=4000000`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `bandwidth_bps=500000`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)
- `bandwidth_bps=1000000`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)
- `bandwidth_bps=2000000`: +0.07 pp ± 0.72 pp (wins=9, ties=10, losses=6, p=0.9768)
- `bandwidth_bps=4000000`: -0.40 pp ± 0.74 pp (wins=4, ties=20, losses=1, p=0.3363)

## Q_ScaleUp (varying `total_jobs`)

| total_jobs | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 30 | B1: G-EDF+FIFO | 40.53 ± 10.07 | 53.1 | 173.0 | 0.913 | 3420 |
| 30 | B2: G-EDF+EDFNet | 22.00 ± 7.79 | 19.1 | 87.3 | 0.907 | 3156 |
| 30 | B3: CPF+CPNet | 53.20 ± 8.11 | 372.3 | 1225.4 | 0.926 | 7189 |
| 30 | B5: Static-CAE | 21.07 ± 9.50 | 15.9 | 58.6 | 0.916 | 7412 |
| 30 | P1-Core (a=0) | 20.00 ± 9.13 | 15.0 | 57.2 | 0.917 | 10619 |
| 30 | P1-Backlog (a=0.5) | 20.13 ± 9.15 | 15.0 | 57.2 | 0.917 | 9530 |
| 30 | P1-Backlog (a=1.0) | 20.13 ± 9.15 | 15.0 | 57.2 | 0.917 | 10744 |
| 30 | P2-Hybrid | 21.33 ± 7.85 | 18.6 | 85.5 | 0.908 | 11618 |
| 30 | P3-TimeHybrid | 20.00 ± 9.13 | 15.0 | 57.2 | 0.917 | 11221 |
| 60 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 9045 |
| 60 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 9277 |
| 60 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 20962 |
| 60 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 18043 |
| 60 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 27298 |
| 60 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 27556 |
| 60 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 27581 |
| 60 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 29540 |
| 60 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 25843 |
| 120 | B1: G-EDF+FIFO | 75.43 ± 6.17 | 342.7 | 712.6 | 0.974 | 32452 |
| 120 | B2: G-EDF+EDFNet | 61.63 ± 8.23 | 163.2 | 404.9 | 0.970 | 30410 |
| 120 | B3: CPF+CPNet | 70.67 ± 5.04 | 1830.5 | 6181.4 | 0.978 | 59181 |
| 120 | B5: Static-CAE | 63.80 ± 8.13 | 167.6 | 383.7 | 0.974 | 51745 |
| 120 | P1-Core (a=0) | 62.37 ± 8.49 | 162.5 | 373.4 | 0.974 | 76925 |
| 120 | P1-Backlog (a=0.5) | 62.40 ± 8.49 | 162.5 | 373.4 | 0.974 | 81506 |
| 120 | P1-Backlog (a=1.0) | 62.40 ± 8.49 | 162.5 | 373.4 | 0.974 | 77728 |
| 120 | P2-Hybrid | 60.93 ± 8.20 | 161.4 | 402.8 | 0.971 | 78719 |
| 120 | P3-TimeHybrid | 62.37 ± 8.49 | 162.0 | 375.1 | 0.974 | 78796 |
| 240 | B1: G-EDF+FIFO | 85.17 ± 4.51 | 629.1 | 1253.8 | 0.987 | 34013 |
| 240 | B2: G-EDF+EDFNet | 74.57 ± 7.19 | 323.2 | 722.7 | 0.984 | 32487 |
| 240 | B3: CPF+CPNet | 73.68 ± 3.89 | 3321.7 | 12515.3 | 0.988 | 63147 |
| 240 | B5: Static-CAE | 78.12 ± 6.43 | 332.6 | 715.1 | 0.985 | 51619 |
| 240 | P1-Core (a=0) | 76.57 ± 6.91 | 325.0 | 706.2 | 0.986 | 79613 |
| 240 | P1-Backlog (a=0.5) | 76.57 ± 6.91 | 325.0 | 706.2 | 0.986 | 74403 |
| 240 | P1-Backlog (a=1.0) | 76.57 ± 6.91 | 325.0 | 706.2 | 0.986 | 75143 |
| 240 | P2-Hybrid | 74.52 ± 7.12 | 321.9 | 722.2 | 0.984 | 78044 |
| 240 | P3-TimeHybrid | 76.57 ± 6.91 | 322.2 | 710.8 | 0.986 | 79565 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `total_jobs=30`: -1.07 pp ± 1.29 pp (wins=6, ties=17, losses=2, p=0.1557)
- `total_jobs=60`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `total_jobs=120`: -1.43 pp ± 0.58 pp (wins=17, ties=6, losses=2, p=0.0003262)
- `total_jobs=240`: -1.55 pp ± 0.63 pp (wins=20, ties=4, losses=1, p=0.0001122)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `total_jobs=30`: -0.67 pp ± 1.41 pp (wins=4, ties=18, losses=3, p=0.3079)
- `total_jobs=60`: -0.40 pp ± 0.85 pp (wins=8, ties=12, losses=5, p=0.4001)
- `total_jobs=120`: -0.70 pp ± 0.94 pp (wins=8, ties=14, losses=3, p=0.1422)
- `total_jobs=240`: -0.05 pp ± 0.20 pp (wins=8, ties=13, losses=4, p=0.6071)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `total_jobs=30`: +1.33 pp ± 2.29 pp (wins=4, ties=9, losses=12, p=0.2039)
- `total_jobs=60`: -1.93 pp ± 1.96 pp (wins=13, ties=4, losses=8, p=0.1301)
- `total_jobs=120`: -1.43 pp ± 1.53 pp (wins=13, ties=0, losses=12, p=0.1421)
- `total_jobs=240`: -2.05 pp ± 1.21 pp (wins=15, ties=3, losses=7, p=0.003843)

**Paired `P3-TimeHybrid - P1-Core` ΔDMR (negative = first better):**
- `total_jobs=30`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `total_jobs=60`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `total_jobs=120`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `total_jobs=240`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `total_jobs=30`: -1.33 pp ± 2.29 pp (wins=12, ties=9, losses=4, p=0.2039)
- `total_jobs=60`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)
- `total_jobs=120`: +1.43 pp ± 1.53 pp (wins=12, ties=0, losses=13, p=0.1421)
- `total_jobs=240`: +2.05 pp ± 1.21 pp (wins=7, ties=3, losses=15, p=0.003843)

## M_HybridThreshold (varying `num_channels`, `hybrid_threshold`)

| q | k/ch | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 9404 |
| 1 | 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 21278 |
| 1 | 1 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 22738 |
| 1 | 2 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 17376 |
| 1 | 2 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 39849 |
| 1 | 2 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 41939 |
| 1 | 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 13125 |
| 1 | 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 31643 |
| 1 | 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 28436 |
| 1 | 8 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 12517 |
| 1 | 8 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 25631 |
| 1 | 8 | P2-Hybrid | 97.47 ± 0.54 | 7125.6 | 0.996 | 26897 |
| 4 | 1 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 8081 |
| 4 | 1 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 25543 |
| 4 | 1 | P2-Hybrid | 11.27 ± 4.39 | 10.9 | 0.882 | 23960 |
| 4 | 2 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 7478 |
| 4 | 2 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 22263 |
| 4 | 2 | P2-Hybrid | 7.53 ± 4.18 | 8.2 | 0.888 | 20181 |
| 4 | 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 6313 |
| 4 | 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 16955 |
| 4 | 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 17777 |
| 4 | 8 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5598 |
| 4 | 8 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 14794 |
| 4 | 8 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 16326 |

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `q=1,k=1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `q=1,k=2`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `q=1,k=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `q=1,k=8`: +0.20 pp ± 0.44 pp (wins=4, ties=14, losses=7, p=0.5827)
- `q=4,k=1`: -1.53 pp ± 1.36 pp (wins=12, ties=8, losses=5, p=0.02586)
- `q=4,k=2`: -5.27 pp ± 1.62 pp (wins=22, ties=3, losses=0, p=3.876e-05)
- `q=4,k=4`: -7.67 pp ± 2.67 pp (wins=21, ties=3, losses=1, p=9.033e-05)
- `q=4,k=8`: -7.67 pp ± 2.67 pp (wins=21, ties=3, losses=1, p=9.033e-05)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `q=1,k=1`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)
- `q=1,k=2`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)
- `q=1,k=4`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)
- `q=1,k=8`: -2.27 pp ± 0.46 pp (wins=23, ties=2, losses=0, p=1.987e-05)
- `q=4,k=1`: +6.13 pp ± 2.66 pp (wins=2, ties=4, losses=19, p=0.0008294)
- `q=4,k=2`: +2.40 pp ± 1.95 pp (wins=2, ties=9, losses=14, p=0.04307)
- `q=4,k=4`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `q=4,k=8`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

## N_Heterogeneous (varying `target_ccr`, `core_profile`)

| CCR | Profile | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Energy |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 0.4 | Homogeneous | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 17942 |
| 0.4 | Homogeneous | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 17954 |
| 0.4 | Homogeneous | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 17941 |
| 0.4 | Homogeneous | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 17940 |
| 0.4 | Homogeneous | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 17953 |
| 0.4 | Homogeneous | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 0.953 | 17940 |
| 0.4 | Homogeneous | P4-Hetero | 42.93 ± 11.59 | 66.1 | 0.953 | 17940 |
| 0.4 | Homogeneous | P5-Energy | 42.93 ± 11.59 | 66.1 | 0.953 | 17940 |
| 0.4 | BigLITTLE | B1: G-EDF+FIFO | 56.27 ± 9.95 | 151.2 | 0.956 | 30185 |
| 0.4 | BigLITTLE | B2: G-EDF+EDFNet | 40.73 ± 10.07 | 63.3 | 0.947 | 30373 |
| 0.4 | BigLITTLE | B5: Static-CAE | 46.67 ± 11.28 | 72.4 | 0.956 | 30194 |
| 0.4 | BigLITTLE | P1-Core (a=0) | 45.20 ± 11.17 | 68.7 | 0.955 | 30186 |
| 0.4 | BigLITTLE | P2-Hybrid | 41.00 ± 10.61 | 63.8 | 0.946 | 30319 |
| 0.4 | BigLITTLE | P3-TimeHybrid | 45.20 ± 11.17 | 68.7 | 0.955 | 30186 |
| 0.4 | BigLITTLE | P4-Hetero | 45.27 ± 11.43 | 69.0 | 0.955 | 30211 |
| 0.4 | BigLITTLE | P5-Energy | 48.40 ± 11.18 | 77.0 | 0.949 | 27622 |
| 1.5 | Homogeneous | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 28238 |
| 1.5 | Homogeneous | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 28252 |
| 1.5 | Homogeneous | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 28238 |
| 1.5 | Homogeneous | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 28238 |
| 1.5 | Homogeneous | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 28244 |
| 1.5 | Homogeneous | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 0.995 | 28240 |
| 1.5 | Homogeneous | P4-Hetero | 99.73 ± 0.24 | 7655.9 | 0.996 | 28238 |
| 1.5 | Homogeneous | P5-Energy | 99.73 ± 0.24 | 7655.9 | 0.996 | 28238 |
| 1.5 | BigLITTLE | B1: G-EDF+FIFO | 99.33 ± 0.33 | 12556.8 | 0.997 | 47234 |
| 1.5 | BigLITTLE | B2: G-EDF+EDFNet | 96.80 ± 0.53 | 7080.9 | 0.995 | 47405 |
| 1.5 | BigLITTLE | B5: Static-CAE | 99.87 ± 0.18 | 7733.0 | 0.997 | 47098 |
| 1.5 | BigLITTLE | P1-Core (a=0) | 99.73 ± 0.24 | 7633.2 | 0.997 | 47115 |
| 1.5 | BigLITTLE | P2-Hybrid | 96.87 ± 0.54 | 7083.0 | 0.997 | 47378 |
| 1.5 | BigLITTLE | P3-TimeHybrid | 97.07 ± 0.47 | 7086.2 | 0.997 | 47385 |
| 1.5 | BigLITTLE | P4-Hetero | 99.67 ± 0.33 | 7633.2 | 0.997 | 47112 |
| 1.5 | BigLITTLE | P5-Energy | 99.93 ± 0.13 | 7703.3 | 0.994 | 39470 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `CCR=0.4,BigLITTLE`: -1.47 pp ± 1.36 pp (wins=14, ties=4, losses=7, p=0.07527)
- `CCR=1.5,Homogeneous`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `CCR=1.5,BigLITTLE`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)

**Paired `P4-Hetero - P1-Core` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `CCR=0.4,BigLITTLE`: +0.07 pp ± 0.89 pp (wins=6, ties=12, losses=7, p=0.8886)
- `CCR=1.5,Homogeneous`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `CCR=1.5,BigLITTLE`: -0.07 pp ± 0.13 pp (wins=1, ties=24, losses=0, p=0.3173)

**Paired `P5-Energy - P1-Core` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `CCR=0.4,BigLITTLE`: +3.20 pp ± 1.94 pp (wins=5, ties=5, losses=15, p=0.005354)
- `CCR=1.5,Homogeneous`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `CCR=1.5,BigLITTLE`: +0.20 pp ± 0.29 pp (wins=1, ties=20, losses=4, p=0.1797)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)
- `CCR=0.4,BigLITTLE`: +4.20 pp ± 1.57 pp (wins=2, ties=2, losses=21, p=0.0003299)
- `CCR=1.5,Homogeneous`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)
- `CCR=1.5,BigLITTLE`: +0.20 pp ± 0.29 pp (wins=1, ties=20, losses=4, p=0.2207)

## R_OverloadAdmission (varying `target_u`, `admission_enabled`)

| target_u | Adm | Policy | Admitted DMR (%) ±95% CI | Admit Rate (%) | Goodput (%) |
| :---: | :---: | :--- | :---: | :---: | :---: |
| 0.85 | 0 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 100.0 | 58.6 |
| 0.85 | 0 | P1-Core (a=0) | 42.93 ± 11.59 | 100.0 | 57.1 |
| 0.85 | 0 | P2-Hybrid | 41.00 ± 10.39 | 100.0 | 59.0 |
| 0.85 | 1 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 41.6 | 41.6 |
| 0.85 | 1 | P1-Core (a=0) | 0.00 ± 0.00 | 41.6 | 41.6 |
| 0.85 | 1 | P2-Hybrid | 0.00 ± 0.00 | 41.6 | 41.6 |
| 1.15 | 0 | B2: G-EDF+EDFNet | 85.33 ± 2.33 | 100.0 | 14.7 |
| 1.15 | 0 | P1-Core (a=0) | 88.93 ± 1.90 | 100.0 | 11.1 |
| 1.15 | 0 | P2-Hybrid | 85.33 ± 2.29 | 100.0 | 14.7 |
| 1.15 | 1 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 33.1 | 33.1 |
| 1.15 | 1 | P1-Core (a=0) | 0.00 ± 0.00 | 33.1 | 33.1 |
| 1.15 | 1 | P2-Hybrid | 0.00 ± 0.00 | 33.1 | 33.1 |
| 1.45 | 0 | B2: G-EDF+EDFNet | 89.00 ± 1.27 | 100.0 | 11.0 |
| 1.45 | 0 | P1-Core (a=0) | 93.00 ± 1.49 | 100.0 | 7.0 |
| 1.45 | 0 | P2-Hybrid | 88.80 ± 1.12 | 100.0 | 11.2 |
| 1.45 | 1 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 27.1 | 27.1 |
| 1.45 | 1 | P1-Core (a=0) | 0.00 ± 0.00 | 27.1 | 27.1 |
| 1.45 | 1 | P2-Hybrid | 0.00 ± 0.00 | 27.1 | 27.1 |

## S_AlphaAblation (varying `comm_mode`, `alpha_param`)

| comm_mode | alpha | DMR (%) ±95% CI | Mean Tard. (us) | Net Util |
| :---: | :---: | :---: | :---: | :---: |
| AlwaysNetwork | 0.0 | 42.93 ± 11.59 | 66.1 | 0.953 |
| AlwaysNetwork | 0.25 | 43.00 ± 11.63 | 66.1 | 0.953 |
| AlwaysNetwork | 0.5 | 43.00 ± 11.63 | 66.1 | 0.953 |
| AlwaysNetwork | 1.0 | 43.00 ± 11.63 | 66.1 | 0.953 |
| AlwaysNetwork | 2.0 | 43.00 ± 11.63 | 66.2 | 0.953 |
| AlwaysNetwork | 4.0 | 43.00 ± 11.63 | 66.3 | 0.953 |
| LocalityAware | 0.0 | 69.40 ± 1.48 | 339.9 | 0.980 |
| LocalityAware | 0.25 | 69.47 ± 1.48 | 339.6 | 0.980 |
| LocalityAware | 0.5 | 69.47 ± 1.47 | 340.2 | 0.980 |
| LocalityAware | 1.0 | 69.93 ± 1.65 | 340.9 | 0.980 |
| LocalityAware | 2.0 | 71.67 ± 1.63 | 363.4 | 0.979 |
| LocalityAware | 4.0 | 72.27 ± 1.51 | 365.5 | 0.979 |

## T_MixedCriticality (30% w=4, 70% w=1)

| CCR | Policy | Unweighted DMR (%) | Weighted DMR (%) ±95% CI | Weighted Tard. (us) |
| :---: | :--- | :---: | :---: | :---: |
| 0.4 | B2: G-EDF+EDFNet | 41.40 | 39.16 ± 10.01 | 63.4 |
| 0.4 | B5: Static-CAE | 43.80 | 41.58 ± 11.04 | 65.0 |
| 0.4 | P1-Core (a=0) | 42.93 | 40.91 ± 11.23 | 62.4 |
| 0.4 | P2-Hybrid | 41.00 | 38.63 ± 9.97 | 62.7 |
| 0.4 | P6-Weighted | 46.40 | 41.79 ± 11.11 | 52.1 |
| 1.5 | B2: G-EDF+EDFNet | 97.27 | 94.46 ± 1.11 | 6723.7 |
| 1.5 | B5: Static-CAE | 99.93 | 99.86 ± 0.28 | 7365.3 |
| 1.5 | P1-Core (a=0) | 99.73 | 99.44 ± 0.51 | 7263.2 |
| 1.5 | P2-Hybrid | 97.27 | 94.46 ± 1.11 | 6724.5 |
| 1.5 | P6-Weighted | 99.67 | 99.30 ± 0.56 | 4477.9 |

## U_AbortPolicy (ContinueOnMiss vs. AbortOnMiss)

| target_u | DeadlinePolicy | Policy | DMR (%) ±95% CI | Goodput (%) |
| :---: | :---: | :--- | :---: | :---: |
| 0.85 | ContinueOnMiss | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 58.6 |
| 0.85 | ContinueOnMiss | P1-Core (a=0) | 42.93 ± 11.59 | 57.1 |
| 0.85 | ContinueOnMiss | P2-Hybrid | 41.00 ± 10.39 | 59.0 |
| 0.85 | AbortOnMiss | B2: G-EDF+EDFNet | 24.67 ± 5.22 | 75.3 |
| 0.85 | AbortOnMiss | P1-Core (a=0) | 28.73 ± 7.53 | 71.3 |
| 0.85 | AbortOnMiss | P2-Hybrid | 23.53 ± 4.94 | 76.5 |
| 1.15 | ContinueOnMiss | B2: G-EDF+EDFNet | 85.33 ± 2.33 | 14.7 |
| 1.15 | ContinueOnMiss | P1-Core (a=0) | 88.93 ± 1.90 | 11.1 |
| 1.15 | ContinueOnMiss | P2-Hybrid | 85.33 ± 2.29 | 14.7 |
| 1.15 | AbortOnMiss | B2: G-EDF+EDFNet | 74.87 ± 2.67 | 25.1 |
| 1.15 | AbortOnMiss | P1-Core (a=0) | 87.00 ± 1.97 | 13.0 |
| 1.15 | AbortOnMiss | P2-Hybrid | 74.80 ± 2.73 | 25.2 |
| 1.45 | ContinueOnMiss | B2: G-EDF+EDFNet | 89.00 ± 1.27 | 11.0 |
| 1.45 | ContinueOnMiss | P1-Core (a=0) | 93.00 ± 1.49 | 7.0 |
| 1.45 | ContinueOnMiss | P2-Hybrid | 88.80 ± 1.12 | 11.2 |
| 1.45 | AbortOnMiss | B2: G-EDF+EDFNet | 87.40 ± 1.39 | 12.6 |
| 1.45 | AbortOnMiss | P1-Core (a=0) | 92.93 ± 1.49 | 7.1 |
| 1.45 | AbortOnMiss | P2-Hybrid | 87.13 ± 1.23 | 12.9 |
