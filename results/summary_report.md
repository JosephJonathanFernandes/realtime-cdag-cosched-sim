# Milestone 9 Empirical Experiment Summary

> **Methodological Note:** All results below are empirical simulation measurements across
> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`
> is the maximum observed tardiness, not a proven worst-case bound. Paired Wilcoxon signed-rank
> p-values use a two-sided tie-corrected normal approximation (`p = 1.0` when all paired diffs are 0).

## A_CCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.1 | B1: G-EDF+FIFO | 0.07 ± 0.13 | 0.0 | 0.0 | 0.253 | 5087 |
| 0.1 | B2: G-EDF+EDFNet | 0.07 ± 0.13 | 0.0 | 0.0 | 0.254 | 5032 |
| 0.1 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 9026 |
| 0.1 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 8717 |
| 0.1 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 13353 |
| 0.1 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 12927 |
| 0.1 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 12472 |
| 0.1 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 12417 |
| 0.1 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 12904 |
| 1.0 | B1: G-EDF+FIFO | 98.40 ± 0.44 | 6788.2 | 8814.0 | 0.993 | 6606 |
| 1.0 | B2: G-EDF+EDFNet | 96.27 ± 0.60 | 3865.1 | 7505.0 | 0.988 | 6158 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 9619.7 | 12069.6 | 0.994 | 13741 |
| 1.0 | B5: Static-CAE | 99.00 ± 0.42 | 4140.7 | 7755.7 | 0.993 | 11054 |
| 1.0 | P1-Core (a=0) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 14472 |
| 1.0 | P1-Backlog (a=0.5) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 14063 |
| 1.0 | P1-Backlog (a=1.0) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 13839 |
| 1.0 | P2-Hybrid | 96.33 ± 0.65 | 3866.0 | 7507.4 | 0.989 | 13772 |
| 1.0 | P3-TimeHybrid | 97.53 ± 0.60 | 3870.5 | 7572.2 | 0.993 | 13248 |
| 3.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30107.7 | 34002.0 | 0.998 | 7107 |
| 3.0 | B2: G-EDF+EDFNet | 98.00 ± 0.38 | 16864.1 | 32237.0 | 0.997 | 6417 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 34469.9 | 37942.1 | 0.998 | 12259 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 19225.9 | 33647.9 | 0.998 | 11370 |
| 3.0 | P1-Core (a=0) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 14963 |
| 3.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 15924 |
| 3.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 14565 |
| 3.0 | P2-Hybrid | 98.33 ± 0.50 | 16867.1 | 32237.0 | 0.997 | 14658 |
| 3.0 | P3-TimeHybrid | 98.07 ± 0.41 | 16864.8 | 32237.0 | 0.997 | 14517 |
| 5.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 53649.9 | 59999.6 | 0.999 | 5706 |
| 5.0 | B2: G-EDF+EDFNet | 98.13 ± 0.44 | 29725.5 | 56835.1 | 0.999 | 5289 |
| 5.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 59286.3 | 63932.6 | 0.999 | 9063 |
| 5.0 | B5: Static-CAE | 100.00 ± 0.00 | 35931.5 | 59661.8 | 0.999 | 8754 |
| 5.0 | P1-Core (a=0) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 11477 |
| 5.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 11155 |
| 5.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 11169 |
| 5.0 | P2-Hybrid | 98.20 ± 0.46 | 29726.4 | 56835.1 | 0.999 | 10847 |
| 5.0 | P3-TimeHybrid | 98.13 ± 0.44 | 29725.5 | 56835.1 | 0.999 | 13029 |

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
| 0.4 | B1: G-EDF+FIFO | 97.53 ± 0.54 | 7462.8 | 10643.2 | 0.995 | 5895 |
| 0.4 | B2: G-EDF+EDFNet | 95.87 ± 0.63 | 4314.8 | 8396.8 | 0.993 | 5153 |
| 0.4 | B3: CPF+CPNet | 99.27 ± 0.38 | 12887.1 | 17878.2 | 0.995 | 10273 |
| 0.4 | B5: Static-CAE | 97.53 ± 0.54 | 4514.8 | 8573.6 | 0.995 | 9728 |
| 0.4 | P1-Core (a=0) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 12096 |
| 0.4 | P1-Backlog (a=0.5) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 11442 |
| 0.4 | P1-Backlog (a=1.0) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 12299 |
| 0.4 | P2-Hybrid | 96.00 ± 0.75 | 4315.1 | 8396.7 | 0.994 | 12305 |
| 0.4 | P3-TimeHybrid | 96.60 ± 0.74 | 4317.6 | 8396.7 | 0.995 | 13311 |
| 0.7 | B1: G-EDF+FIFO | 99.07 ± 0.38 | 11592.3 | 14370.8 | 0.996 | 8231 |
| 0.7 | B2: G-EDF+EDFNet | 96.60 ± 0.44 | 6584.3 | 12716.4 | 0.993 | 7877 |
| 0.7 | B3: CPF+CPNet | 100.00 ± 0.00 | 15306.8 | 18421.4 | 0.996 | 13762 |
| 0.7 | B5: Static-CAE | 99.67 ± 0.33 | 7077.0 | 13138.3 | 0.996 | 12496 |
| 0.7 | P1-Core (a=0) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 17730 |
| 0.7 | P1-Backlog (a=0.5) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 18176 |
| 0.7 | P1-Backlog (a=1.0) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 16833 |
| 0.7 | P2-Hybrid | 96.73 ± 0.44 | 6585.2 | 12716.4 | 0.994 | 17279 |
| 0.7 | P3-TimeHybrid | 96.93 ± 0.45 | 6587.6 | 12716.4 | 0.995 | 17663 |
| 0.95 | B1: G-EDF+FIFO | 99.93 ± 0.13 | 13076.8 | 15355.5 | 0.996 | 7323 |
| 0.95 | B2: G-EDF+EDFNet | 97.47 ± 0.50 | 7380.5 | 14216.2 | 0.992 | 6552 |
| 0.95 | B3: CPF+CPNet | 100.00 ± 0.00 | 16115.6 | 18591.5 | 0.996 | 11854 |
| 0.95 | B5: Static-CAE | 99.93 ± 0.13 | 8110.8 | 14740.5 | 0.996 | 11689 |
| 0.95 | P1-Core (a=0) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 15257 |
| 0.95 | P1-Backlog (a=0.5) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 14836 |
| 0.95 | P1-Backlog (a=1.0) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 15381 |
| 0.95 | P2-Hybrid | 97.33 ± 0.57 | 7382.3 | 14216.2 | 0.994 | 15542 |
| 0.95 | P3-TimeHybrid | 97.67 ± 0.46 | 7384.3 | 14216.2 | 0.995 | 15746 |
| 1.15 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 13813.1 | 15856.9 | 0.996 | 6318 |
| 1.15 | B2: G-EDF+EDFNet | 97.67 ± 0.53 | 7762.6 | 14945.7 | 0.992 | 6044 |
| 1.15 | B3: CPF+CPNet | 100.00 ± 0.00 | 16509.5 | 18698.8 | 0.996 | 10708 |
| 1.15 | B5: Static-CAE | 100.00 ± 0.00 | 8678.5 | 15518.9 | 0.996 | 10113 |
| 1.15 | P1-Core (a=0) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 13563 |
| 1.15 | P1-Backlog (a=0.5) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 13468 |
| 1.15 | P1-Backlog (a=1.0) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 13580 |
| 1.15 | P2-Hybrid | 97.73 ± 0.53 | 7764.3 | 14945.7 | 0.995 | 13822 |
| 1.15 | P3-TimeHybrid | 97.80 ± 0.41 | 7767.0 | 14945.7 | 0.995 | 13571 |
| 1.3 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14223.2 | 16201.8 | 0.996 | 8420 |
| 1.3 | B2: G-EDF+EDFNet | 97.53 ± 0.54 | 7970.7 | 15329.2 | 0.992 | 6449 |
| 1.3 | B3: CPF+CPNet | 100.00 ± 0.00 | 16725.3 | 18758.6 | 0.996 | 11827 |
| 1.3 | B5: Static-CAE | 100.00 ± 0.00 | 9020.9 | 15947.8 | 0.996 | 10688 |
| 1.3 | P1-Core (a=0) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 14713 |
| 1.3 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 14500 |
| 1.3 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 14060 |
| 1.3 | P2-Hybrid | 97.67 ± 0.53 | 7972.6 | 15329.2 | 0.994 | 14293 |
| 1.3 | P3-TimeHybrid | 97.87 ± 0.40 | 7974.5 | 15329.2 | 0.996 | 14483 |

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
| 1.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 11863.7 | 14208.0 | 0.995 | 6252 |
| 1.0 | B2: G-EDF+EDFNet | 98.67 ± 0.27 | 7111.8 | 13549.5 | 0.995 | 5581 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 15147.4 | 16948.3 | 0.996 | 10082 |
| 1.0 | B5: Static-CAE | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 9490 |
| 1.0 | P1-Core (a=0) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 13428 |
| 1.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 12652 |
| 1.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 13293 |
| 1.0 | P2-Hybrid | 98.67 ± 0.27 | 7113.0 | 13549.5 | 0.995 | 13464 |
| 1.0 | P3-TimeHybrid | 99.20 ± 0.33 | 7120.6 | 13549.5 | 0.995 | 13547 |
| 3.0 | B1: G-EDF+FIFO | 99.87 ± 0.18 | 11314.6 | 13451.9 | 0.995 | 6430 |
| 3.0 | B2: G-EDF+EDFNet | 97.47 ± 0.33 | 6482.6 | 12460.7 | 0.993 | 6163 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 13911.0 | 16345.4 | 0.996 | 11293 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 6988.6 | 12853.6 | 0.995 | 10945 |
| 3.0 | P1-Core (a=0) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 14623 |
| 3.0 | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 13745 |
| 3.0 | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 13669 |
| 3.0 | P2-Hybrid | 97.40 ± 0.33 | 6483.8 | 12460.7 | 0.994 | 13651 |
| 3.0 | P3-TimeHybrid | 97.87 ± 0.35 | 6489.4 | 12460.7 | 0.995 | 13880 |
| 10.0 | B1: G-EDF+FIFO | 99.13 ± 0.33 | 16568.9 | 19930.4 | 0.997 | 6231 |
| 10.0 | B2: G-EDF+EDFNet | 97.00 ± 0.71 | 9259.1 | 17873.9 | 0.991 | 5840 |
| 10.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 21083.5 | 24799.6 | 0.997 | 10781 |
| 10.0 | B5: Static-CAE | 99.93 ± 0.13 | 10219.8 | 18610.8 | 0.997 | 10028 |
| 10.0 | P1-Core (a=0) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 14318 |
| 10.0 | P1-Backlog (a=0.5) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 13369 |
| 10.0 | P1-Backlog (a=1.0) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 14171 |
| 10.0 | P2-Hybrid | 96.93 ± 0.70 | 9260.4 | 17873.9 | 0.993 | 14074 |
| 10.0 | P3-TimeHybrid | 97.07 ± 0.71 | 9261.2 | 17873.9 | 0.994 | 14143 |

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
| 2 | B1: G-EDF+FIFO | 97.67 ± 0.46 | 8017.8 | 11229.6 | 0.995 | 8686 |
| 2 | B2: G-EDF+EDFNet | 96.07 ± 0.62 | 4626.4 | 8981.0 | 0.993 | 8530 |
| 2 | B3: CPF+CPNet | 99.67 ± 0.27 | 13273.4 | 18001.4 | 0.996 | 17432 |
| 2 | B5: Static-CAE | 97.80 ± 0.45 | 4852.6 | 9201.6 | 0.995 | 15301 |
| 2 | P1-Core (a=0) | 97.53 ± 0.57 | 4805.4 | 9158.5 | 0.995 | 23185 |
| 2 | P1-Backlog (a=0.5) | 97.60 ± 0.57 | 4805.4 | 9158.5 | 0.995 | 19103 |
| 2 | P1-Backlog (a=1.0) | 97.60 ± 0.57 | 4805.5 | 9158.5 | 0.995 | 20396 |
| 2 | P2-Hybrid | 96.07 ± 0.65 | 4626.2 | 8980.4 | 0.994 | 19246 |
| 2 | P3-TimeHybrid | 96.93 ± 0.64 | 4628.8 | 8980.4 | 0.995 | 18774 |
| 4 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 11938 |
| 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 10276 |
| 4 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 21282 |
| 4 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 17424 |
| 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 25492 |
| 4 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 23631 |
| 4 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 24064 |
| 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 26531 |
| 4 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 26928 |
| 8 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14969.1 | 16883.3 | 0.996 | 10027 |
| 8 | B2: G-EDF+EDFNet | 97.40 ± 0.43 | 8340.0 | 16027.5 | 0.992 | 9296 |
| 8 | B3: CPF+CPNet | 100.00 ± 0.00 | 17114.8 | 18873.9 | 0.996 | 16846 |
| 8 | B5: Static-CAE | 100.00 ± 0.00 | 9753.0 | 16727.8 | 0.996 | 15927 |
| 8 | P1-Core (a=0) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 21189 |
| 8 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 21565 |
| 8 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 21152 |
| 8 | P2-Hybrid | 97.47 ± 0.43 | 8341.7 | 16027.5 | 0.994 | 22309 |
| 8 | P3-TimeHybrid | 97.80 ± 0.49 | 8344.0 | 16027.5 | 0.996 | 21646 |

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
| 0 | B1: G-EDF+FIFO | 96.40 ± 1.17 | 3679.8 | 5139.7 | 0.991 | 3505 |
| 0 | B2: G-EDF+EDFNet | 94.13 ± 1.40 | 2470.7 | 4953.6 | 0.987 | 3450 |
| 0 | B3: CPF+CPNet | 98.87 ± 0.62 | 5030.1 | 7243.3 | 0.992 | 7118 |
| 0 | B5: Static-CAE | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 7280 |
| 0 | P1-Core (a=0) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 11145 |
| 0 | P1-Backlog (a=0.5) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 10901 |
| 0 | P1-Backlog (a=1.0) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 10240 |
| 0 | P2-Hybrid | 94.73 ± 1.33 | 2472.2 | 4965.2 | 0.988 | 10872 |
| 0 | P3-TimeHybrid | 96.60 ± 1.23 | 2476.3 | 4998.2 | 0.990 | 10634 |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 12744 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 11908 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 20248 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 20379 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 28602 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 24016 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 26153 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 30663 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 30219 |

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
| 0.25 | B1: G-EDF+FIFO | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 6868 |
| 0.25 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.595 | 7254 |
| 0.25 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 13848 |
| 0.25 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 13219 |
| 0.25 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 19619 |
| 0.25 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 19461 |
| 0.25 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 18101 |
| 0.25 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 18770 |
| 0.25 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 18836 |
| 0.4 | B1: G-EDF+FIFO | 29.60 ± 8.95 | 40.2 | 137.9 | 0.924 | 7357 |
| 0.4 | B2: G-EDF+EDFNet | 12.00 ± 6.45 | 11.1 | 43.3 | 0.919 | 7135 |
| 0.4 | B3: CPF+CPNet | 41.00 ± 7.01 | 402.1 | 1680.4 | 0.932 | 16058 |
| 0.4 | B5: Static-CAE | 11.13 ± 6.99 | 9.7 | 35.4 | 0.928 | 13126 |
| 0.4 | P1-Core (a=0) | 10.33 ± 6.95 | 9.0 | 32.4 | 0.927 | 18780 |
| 0.4 | P1-Backlog (a=0.5) | 10.33 ± 6.95 | 9.0 | 32.8 | 0.927 | 19113 |
| 0.4 | P1-Backlog (a=1.0) | 10.33 ± 6.95 | 9.0 | 32.8 | 0.927 | 19920 |
| 0.4 | P2-Hybrid | 11.53 ± 6.29 | 10.9 | 41.4 | 0.920 | 21462 |
| 0.4 | P3-TimeHybrid | 10.33 ± 6.95 | 9.0 | 32.4 | 0.927 | 20586 |
| 0.55 | B1: G-EDF+FIFO | 91.73 ± 1.57 | 1331.8 | 2258.5 | 0.982 | 6660 |
| 0.55 | B2: G-EDF+EDFNet | 84.67 ± 2.65 | 698.5 | 1516.4 | 0.969 | 6220 |
| 0.55 | B3: CPF+CPNet | 97.60 ± 0.87 | 3586.5 | 5985.9 | 0.983 | 13175 |
| 0.55 | B5: Static-CAE | 88.47 ± 2.33 | 747.6 | 1573.9 | 0.979 | 11690 |
| 0.55 | P1-Core (a=0) | 87.60 ± 2.61 | 733.4 | 1561.9 | 0.979 | 17665 |
| 0.55 | P1-Backlog (a=0.5) | 87.60 ± 2.61 | 733.4 | 1561.9 | 0.979 | 16523 |
| 0.55 | P1-Backlog (a=1.0) | 87.60 ± 2.61 | 733.5 | 1561.9 | 0.979 | 16565 |
| 0.55 | P2-Hybrid | 84.60 ± 2.60 | 698.4 | 1516.8 | 0.970 | 16325 |
| 0.55 | P3-TimeHybrid | 87.60 ± 2.61 | 704.8 | 1561.2 | 0.980 | 16323 |
| 0.7 | B1: G-EDF+FIFO | 95.80 ± 0.82 | 2964.6 | 4396.8 | 0.988 | 6120 |
| 0.7 | B2: G-EDF+EDFNet | 90.73 ± 1.32 | 1638.3 | 3346.4 | 0.979 | 6733 |
| 0.7 | B3: CPF+CPNet | 99.13 ± 0.43 | 5530.8 | 8001.9 | 0.989 | 11999 |
| 0.7 | B5: Static-CAE | 94.13 ± 1.21 | 1743.4 | 3466.3 | 0.987 | 10319 |
| 0.7 | P1-Core (a=0) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 14540 |
| 0.7 | P1-Backlog (a=0.5) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 14317 |
| 0.7 | P1-Backlog (a=1.0) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 14364 |
| 0.7 | P2-Hybrid | 90.80 ± 1.34 | 1638.0 | 3350.4 | 0.980 | 15454 |
| 0.7 | P3-TimeHybrid | 92.00 ± 1.16 | 1641.7 | 3451.5 | 0.987 | 14682 |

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
| AlwaysNetwork | B1: G-EDF+FIFO | 99.53 ± 0.30 | 12584.5 | 15051.6 | 0.996 | 6913 |
| AlwaysNetwork | B2: G-EDF+EDFNet | 97.60 ± 0.57 | 7121.7 | 13749.7 | 0.992 | 6360 |
| AlwaysNetwork | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.3 | 18529.8 | 0.996 | 11860 |
| AlwaysNetwork | B5: Static-CAE | 99.93 ± 0.13 | 7761.9 | 14217.1 | 0.996 | 10969 |
| AlwaysNetwork | P1-Core (a=0) | 99.80 ± 0.22 | 7662.1 | 14191.0 | 0.996 | 14757 |
| AlwaysNetwork | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 7662.3 | 14191.0 | 0.996 | 14502 |
| AlwaysNetwork | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 7662.8 | 14191.0 | 0.996 | 15007 |
| AlwaysNetwork | P2-Hybrid | 97.60 ± 0.57 | 7123.2 | 13749.7 | 0.994 | 14525 |
| AlwaysNetwork | P3-TimeHybrid | 97.60 ± 0.54 | 7125.1 | 13749.7 | 0.995 | 14889 |
| LocalityAware | B1: G-EDF+FIFO | 79.40 ± 1.25 | 604.2 | 1266.0 | 0.982 | 4429 |
| LocalityAware | B2: G-EDF+EDFNet | 68.00 ± 1.47 | 326.0 | 846.0 | 0.979 | 4231 |
| LocalityAware | B3: CPF+CPNet | 66.20 ± 1.80 | 1414.5 | 4498.6 | 0.984 | 9121 |
| LocalityAware | B5: Static-CAE | 69.40 ± 1.48 | 339.9 | 862.1 | 0.980 | 8010 |
| LocalityAware | P1-Core (a=0) | 69.40 ± 1.48 | 339.9 | 862.1 | 0.980 | 11974 |
| LocalityAware | P1-Backlog (a=0.5) | 69.47 ± 1.47 | 340.2 | 862.1 | 0.980 | 11992 |
| LocalityAware | P1-Backlog (a=1.0) | 69.93 ± 1.65 | 340.9 | 862.1 | 0.980 | 11968 |
| LocalityAware | P2-Hybrid | 68.07 ± 1.46 | 326.2 | 847.4 | 0.980 | 12452 |
| LocalityAware | P3-TimeHybrid | 68.40 ± 1.38 | 326.8 | 858.7 | 0.980 | 12437 |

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
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 6232 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 6007 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 11060 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 10624 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 15287 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 13929 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 14204 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 14654 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 14966 |
| 2 | B1: G-EDF+FIFO | 97.07 ± 0.74 | 3780.3 | 5348.0 | 0.986 | 6336 |
| 2 | B2: G-EDF+EDFNet | 92.20 ± 0.82 | 2119.6 | 4278.7 | 0.970 | 5948 |
| 2 | B3: CPF+CPNet | 99.60 ± 0.34 | 6338.1 | 8702.7 | 0.989 | 10392 |
| 2 | B5: Static-CAE | 96.67 ± 0.94 | 2321.4 | 4409.3 | 0.986 | 9378 |
| 2 | P1-Core (a=0) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 13435 |
| 2 | P1-Backlog (a=0.5) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 13307 |
| 2 | P1-Backlog (a=1.0) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 13353 |
| 2 | P2-Hybrid | 91.93 ± 0.94 | 2120.1 | 4319.7 | 0.979 | 14645 |
| 2 | P3-TimeHybrid | 94.07 ± 1.07 | 2123.0 | 4388.4 | 0.985 | 14023 |
| 4 | B1: G-EDF+FIFO | 22.33 ± 7.61 | 28.3 | 117.3 | 0.886 | 4618 |
| 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 61.6 | 0.881 | 4955 |
| 4 | B3: CPF+CPNet | 29.33 ± 8.00 | 280.8 | 1243.2 | 0.896 | 8757 |
| 4 | B5: Static-CAE | 5.80 ± 5.45 | 5.0 | 18.4 | 0.892 | 8710 |
| 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 15.3 | 0.893 | 12695 |
| 4 | P1-Backlog (a=0.5) | 5.07 ± 5.28 | 4.1 | 15.5 | 0.893 | 12299 |
| 4 | P1-Backlog (a=1.0) | 5.27 ± 5.26 | 4.3 | 15.6 | 0.893 | 13129 |
| 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 17.2 | 0.893 | 12676 |
| 4 | P3-TimeHybrid | 5.13 ± 5.27 | 4.1 | 15.3 | 0.893 | 13473 |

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
| NonPreemptive | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 4358 |
| NonPreemptive | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 4344 |
| NonPreemptive | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 8901 |
| NonPreemptive | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 8101 |
| NonPreemptive | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 12112 |
| NonPreemptive | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 11842 |
| NonPreemptive | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 11681 |
| NonPreemptive | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 11852 |
| NonPreemptive | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 12268 |
| Preemptive | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 380.1 | 0.949 | 4695 |
| Preemptive | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 206.8 | 0.940 | 4867 |
| Preemptive | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 2722.5 | 0.959 | 9777 |
| Preemptive | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 182.8 | 0.952 | 8567 |
| Preemptive | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 12030 |
| Preemptive | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 12087 |
| Preemptive | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 12189 |
| Preemptive | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 202.0 | 0.941 | 12842 |
| Preemptive | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 12255 |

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
| 0 | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 380.1 | 0.949 | 4684 |
| 0 | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 206.8 | 0.940 | 5028 |
| 0 | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 2722.5 | 0.959 | 9074 |
| 0 | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 182.8 | 0.952 | 9715 |
| 0 | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 11841 |
| 0 | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 12378 |
| 0 | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 12398 |
| 0 | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 202.0 | 0.941 | 12079 |
| 0 | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 11865 |
| 5 | B1: G-EDF+FIFO | 59.27 ± 9.64 | 161.7 | 381.4 | 0.949 | 4608 |
| 5 | B2: G-EDF+EDFNet | 41.07 ± 10.23 | 67.8 | 207.1 | 0.940 | 4591 |
| 5 | B3: CPF+CPNet | 63.87 ± 6.63 | 884.4 | 2688.6 | 0.959 | 9520 |
| 5 | B5: Static-CAE | 43.87 ± 11.42 | 68.6 | 183.0 | 0.952 | 8129 |
| 5 | P1-Core (a=0) | 42.67 ± 11.57 | 66.0 | 180.7 | 0.952 | 11793 |
| 5 | P1-Backlog (a=0.5) | 42.73 ± 11.55 | 66.0 | 181.0 | 0.952 | 11978 |
| 5 | P1-Backlog (a=1.0) | 42.73 ± 11.55 | 66.1 | 181.0 | 0.952 | 12208 |
| 5 | P2-Hybrid | 40.80 ± 10.52 | 67.2 | 201.6 | 0.941 | 11912 |
| 5 | P3-TimeHybrid | 42.67 ± 11.57 | 66.0 | 180.7 | 0.952 | 11676 |
| 15 | B1: G-EDF+FIFO | 59.33 ± 9.81 | 162.1 | 384.6 | 0.949 | 4815 |
| 15 | B2: G-EDF+EDFNet | 42.73 ± 10.15 | 70.3 | 214.6 | 0.940 | 4591 |
| 15 | B3: CPF+CPNet | 64.53 ± 6.73 | 884.7 | 2715.4 | 0.959 | 10214 |
| 15 | B5: Static-CAE | 44.47 ± 11.40 | 69.8 | 184.5 | 0.951 | 8928 |
| 15 | P1-Core (a=0) | 43.20 ± 11.49 | 67.7 | 183.0 | 0.952 | 13426 |
| 15 | P1-Backlog (a=0.5) | 43.27 ± 11.53 | 67.7 | 183.2 | 0.952 | 13897 |
| 15 | P1-Backlog (a=1.0) | 43.33 ± 11.53 | 67.8 | 183.3 | 0.952 | 12855 |
| 15 | P2-Hybrid | 42.00 ± 10.62 | 69.0 | 208.2 | 0.941 | 13126 |
| 15 | P3-TimeHybrid | 43.20 ± 11.49 | 67.7 | 183.0 | 0.952 | 13096 |
| 30 | B1: G-EDF+FIFO | 62.20 ± 8.99 | 170.4 | 398.8 | 0.947 | 5307 |
| 30 | B2: G-EDF+EDFNet | 46.47 ± 9.83 | 76.8 | 228.7 | 0.938 | 5452 |
| 30 | B3: CPF+CPNet | 64.80 ± 6.96 | 878.8 | 2698.4 | 0.958 | 9857 |
| 30 | B5: Static-CAE | 47.00 ± 11.28 | 74.9 | 195.0 | 0.951 | 9144 |
| 30 | P1-Core (a=0) | 45.20 ± 11.45 | 71.6 | 189.4 | 0.951 | 13553 |
| 30 | P1-Backlog (a=0.5) | 45.27 ± 11.47 | 71.7 | 189.4 | 0.951 | 13811 |
| 30 | P1-Backlog (a=1.0) | 45.73 ± 11.40 | 73.4 | 193.6 | 0.951 | 13659 |
| 30 | P2-Hybrid | 46.13 ± 9.97 | 76.3 | 230.9 | 0.938 | 14127 |
| 30 | P3-TimeHybrid | 45.20 ± 11.45 | 71.6 | 189.4 | 0.951 | 13234 |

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
| 0.5 | B1: G-EDF+FIFO | 51.73 ± 10.58 | 135.5 | 336.0 | 0.958 | 4001 |
| 0.5 | B2: G-EDF+EDFNet | 33.33 ± 10.08 | 49.0 | 162.2 | 0.948 | 3905 |
| 0.5 | B3: CPF+CPNet | 63.33 ± 6.35 | 877.7 | 2744.9 | 0.964 | 8015 |
| 0.5 | B5: Static-CAE | 38.53 ± 11.50 | 56.2 | 159.1 | 0.958 | 7888 |
| 0.5 | P1-Core (a=0) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 10831 |
| 0.5 | P1-Backlog (a=0.5) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 10670 |
| 0.5 | P1-Backlog (a=1.0) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 10467 |
| 0.5 | P2-Hybrid | 33.27 ± 10.10 | 49.2 | 163.3 | 0.949 | 10827 |
| 0.5 | P3-TimeHybrid | 37.00 ± 11.29 | 52.8 | 153.6 | 0.959 | 10950 |
| 0.7 | B1: G-EDF+FIFO | 55.27 ± 10.25 | 145.7 | 356.8 | 0.955 | 3988 |
| 0.7 | B2: G-EDF+EDFNet | 38.00 ± 10.28 | 57.2 | 181.9 | 0.945 | 3961 |
| 0.7 | B3: CPF+CPNet | 63.73 ± 6.18 | 899.3 | 2794.7 | 0.962 | 8089 |
| 0.7 | B5: Static-CAE | 40.87 ± 11.49 | 61.2 | 168.8 | 0.956 | 7581 |
| 0.7 | P1-Core (a=0) | 39.33 ± 11.39 | 57.9 | 164.0 | 0.956 | 10977 |
| 0.7 | P1-Backlog (a=0.5) | 39.33 ± 11.39 | 57.8 | 164.0 | 0.956 | 11017 |
| 0.7 | P1-Backlog (a=1.0) | 39.33 ± 11.39 | 57.8 | 164.0 | 0.956 | 11236 |
| 0.7 | P2-Hybrid | 36.80 ± 10.30 | 56.2 | 177.6 | 0.947 | 11478 |
| 0.7 | P3-TimeHybrid | 39.33 ± 11.39 | 57.9 | 164.0 | 0.956 | 11292 |
| 1.0 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 4869 |
| 1.0 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 4099 |
| 1.0 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 8603 |
| 1.0 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 8537 |
| 1.0 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 12055 |
| 1.0 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 11964 |
| 1.0 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 12278 |
| 1.0 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 12163 |
| 1.0 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 12046 |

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
| 2 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 274.6 | 0.898 | 6701 |
| 2 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 72.1 | 0.898 | 6690 |
| 2 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 1078.9 | 0.903 | 21435 |
| 2 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 43.7 | 0.902 | 22070 |
| 2 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 39.4 | 0.902 | 32044 |
| 2 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 39.4 | 0.902 | 31349 |
| 2 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 39.4 | 0.902 | 32164 |
| 2 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 71.6 | 0.898 | 32234 |
| 2 | P3-TimeHybrid | 11.20 ± 6.95 | 10.1 | 39.4 | 0.902 | 37250 |
| 3 | B1: G-EDF+FIFO | 63.93 ± 8.89 | 197.6 | 549.5 | 0.949 | 8536 |
| 3 | B2: G-EDF+EDFNet | 43.40 ± 10.70 | 61.5 | 182.2 | 0.948 | 7968 |
| 3 | B3: CPF+CPNet | 53.20 ± 6.36 | 583.2 | 2461.5 | 0.959 | 18997 |
| 3 | B5: Static-CAE | 39.40 ± 11.04 | 54.5 | 148.6 | 0.956 | 18917 |
| 3 | P1-Core (a=0) | 38.93 ± 10.97 | 50.9 | 141.4 | 0.956 | 32975 |
| 3 | P1-Backlog (a=0.5) | 38.93 ± 10.97 | 50.9 | 142.1 | 0.956 | 33723 |
| 3 | P1-Backlog (a=1.0) | 38.87 ± 10.95 | 50.9 | 142.1 | 0.956 | 34636 |
| 3 | P2-Hybrid | 42.20 ± 10.43 | 60.8 | 181.3 | 0.949 | 31522 |
| 3 | P3-TimeHybrid | 38.93 ± 10.97 | 50.9 | 141.4 | 0.956 | 30957 |
| 4 | B1: G-EDF+FIFO | 63.00 ± 8.81 | 186.3 | 510.0 | 0.949 | 8530 |
| 4 | B2: G-EDF+EDFNet | 42.80 ± 10.69 | 55.3 | 170.8 | 0.948 | 8378 |
| 4 | B3: CPF+CPNet | 51.27 ± 6.25 | 527.8 | 2287.9 | 0.959 | 20422 |
| 4 | B5: Static-CAE | 38.40 ± 11.81 | 48.8 | 131.3 | 0.956 | 19863 |
| 4 | P1-Core (a=0) | 37.07 ± 11.75 | 45.2 | 124.7 | 0.957 | 35519 |
| 4 | P1-Backlog (a=0.5) | 37.13 ± 11.75 | 45.2 | 124.7 | 0.957 | 35048 |
| 4 | P1-Backlog (a=1.0) | 37.07 ± 11.73 | 45.2 | 124.7 | 0.957 | 35805 |
| 4 | P2-Hybrid | 42.27 ± 10.37 | 54.6 | 168.1 | 0.949 | 36295 |
| 4 | P3-TimeHybrid | 37.07 ± 11.75 | 45.2 | 124.7 | 0.957 | 35013 |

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
| 0.0 | B1: G-EDF+FIFO | 49.80 ± 8.43 | 100.7 | 290.6 | 0.947 | 5463 |
| 0.0 | B2: G-EDF+EDFNet | 30.67 ± 8.21 | 39.1 | 141.9 | 0.941 | 4794 |
| 0.0 | B3: CPF+CPNet | 57.73 ± 6.21 | 634.5 | 2298.9 | 0.956 | 9590 |
| 0.0 | B5: Static-CAE | 30.20 ± 10.06 | 38.0 | 123.8 | 0.948 | 9099 |
| 0.0 | P1-Core (a=0) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 14179 |
| 0.0 | P1-Backlog (a=0.5) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 14609 |
| 0.0 | P1-Backlog (a=1.0) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 13311 |
| 0.0 | P2-Hybrid | 29.80 ± 8.20 | 38.3 | 138.9 | 0.942 | 13348 |
| 0.0 | P3-TimeHybrid | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 13107 |
| 0.35 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 5028 |
| 0.35 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 4812 |
| 0.35 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 9967 |
| 0.35 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 10045 |
| 0.35 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 13951 |
| 0.35 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 13466 |
| 0.35 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 13244 |
| 0.35 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 15210 |
| 0.35 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 14424 |
| 0.7 | B1: G-EDF+FIFO | 59.80 ± 9.69 | 162.6 | 385.2 | 0.948 | 4613 |
| 0.7 | B2: G-EDF+EDFNet | 42.87 ± 10.48 | 69.7 | 213.2 | 0.937 | 4535 |
| 0.7 | B3: CPF+CPNet | 64.40 ± 6.59 | 873.4 | 2730.4 | 0.956 | 10546 |
| 0.7 | B5: Static-CAE | 44.00 ± 11.75 | 69.4 | 183.2 | 0.949 | 10356 |
| 0.7 | P1-Core (a=0) | 43.07 ± 11.53 | 66.8 | 180.4 | 0.949 | 15622 |
| 0.7 | P1-Backlog (a=0.5) | 43.13 ± 11.51 | 66.8 | 180.4 | 0.949 | 13067 |
| 0.7 | P1-Backlog (a=1.0) | 43.13 ± 11.51 | 66.8 | 180.4 | 0.949 | 13564 |
| 0.7 | P2-Hybrid | 42.13 ± 10.40 | 69.1 | 212.0 | 0.938 | 12858 |
| 0.7 | P3-TimeHybrid | 43.07 ± 11.53 | 66.8 | 180.4 | 0.949 | 12517 |
| 0.95 | B1: G-EDF+FIFO | 59.87 ± 9.44 | 161.3 | 374.8 | 0.946 | 5230 |
| 0.95 | B2: G-EDF+EDFNet | 42.73 ± 10.32 | 69.1 | 212.3 | 0.935 | 5751 |
| 0.95 | B3: CPF+CPNet | 64.67 ± 6.69 | 877.7 | 2703.8 | 0.955 | 10742 |
| 0.95 | B5: Static-CAE | 44.00 ± 11.75 | 70.3 | 185.5 | 0.946 | 10977 |
| 0.95 | P1-Core (a=0) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 14787 |
| 0.95 | P1-Backlog (a=0.5) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 12327 |
| 0.95 | P1-Backlog (a=1.0) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 13142 |
| 0.95 | P2-Hybrid | 42.07 ± 10.48 | 68.5 | 209.7 | 0.937 | 15067 |
| 0.95 | P3-TimeHybrid | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 17340 |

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
| 500000 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30534.3 | 34414.5 | 0.998 | 7554 |
| 500000 | B2: G-EDF+EDFNet | 99.00 ± 0.33 | 17328.0 | 32833.9 | 0.997 | 8332 |
| 500000 | B3: CPF+CPNet | 100.00 ± 0.00 | 34895.2 | 38370.0 | 0.998 | 14169 |
| 500000 | B5: Static-CAE | 100.00 ± 0.00 | 19670.4 | 34060.1 | 0.998 | 12744 |
| 500000 | P1-Core (a=0) | 100.00 ± 0.00 | 19333.7 | 34042.7 | 0.998 | 20144 |
| 500000 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 19333.7 | 34042.7 | 0.998 | 17245 |
| 500000 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 19333.7 | 34042.7 | 0.998 | 19529 |
| 500000 | P2-Hybrid | 99.27 ± 0.33 | 17331.0 | 32833.9 | 0.997 | 16796 |
| 500000 | P3-TimeHybrid | 99.13 ± 0.33 | 17328.8 | 32833.9 | 0.997 | 17743 |
| 1000000 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 9724 |
| 1000000 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 7252 |
| 1000000 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 12522 |
| 1000000 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 14923 |
| 1000000 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 17583 |
| 1000000 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 18190 |
| 1000000 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 17321 |
| 1000000 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 17777 |
| 1000000 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 18669 |
| 2000000 | B1: G-EDF+FIFO | 96.47 ± 0.71 | 3809.2 | 5401.2 | 0.990 | 6227 |
| 2000000 | B2: G-EDF+EDFNet | 91.20 ± 0.93 | 2092.1 | 4270.4 | 0.982 | 7241 |
| 2000000 | B3: CPF+CPNet | 99.67 ± 0.33 | 6352.8 | 8714.4 | 0.991 | 13886 |
| 2000000 | B5: Static-CAE | 94.33 ± 1.00 | 2234.9 | 4415.9 | 0.989 | 11207 |
| 2000000 | P1-Core (a=0) | 93.73 ± 1.14 | 2205.4 | 4399.5 | 0.989 | 14982 |
| 2000000 | P1-Backlog (a=0.5) | 93.73 ± 1.14 | 2205.4 | 4399.5 | 0.989 | 14194 |
| 2000000 | P1-Backlog (a=1.0) | 93.73 ± 1.14 | 2205.4 | 4399.5 | 0.989 | 14787 |
| 2000000 | P2-Hybrid | 91.20 ± 0.93 | 2092.4 | 4272.8 | 0.982 | 15744 |
| 2000000 | P3-TimeHybrid | 91.27 ± 1.18 | 2095.8 | 4392.7 | 0.989 | 16033 |
| 4000000 | B1: G-EDF+FIFO | 11.53 ± 7.14 | 16.7 | 61.0 | 0.934 | 5229 |
| 4000000 | B2: G-EDF+EDFNet | 2.60 ± 2.86 | 2.2 | 11.8 | 0.924 | 3863 |
| 4000000 | B3: CPF+CPNet | 37.80 ± 7.86 | 421.0 | 1729.0 | 0.943 | 8276 |
| 4000000 | B5: Static-CAE | 2.33 ± 3.20 | 2.1 | 11.0 | 0.935 | 8725 |
| 4000000 | P1-Core (a=0) | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 11133 |
| 4000000 | P1-Backlog (a=0.5) | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 10323 |
| 4000000 | P1-Backlog (a=1.0) | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 10911 |
| 4000000 | P2-Hybrid | 2.53 ± 2.79 | 2.3 | 13.2 | 0.926 | 12961 |
| 4000000 | P3-TimeHybrid | 2.13 ± 2.92 | 2.0 | 9.8 | 0.935 | 13575 |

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
| 30 | B1: G-EDF+FIFO | 40.53 ± 10.07 | 53.1 | 173.0 | 0.913 | 1370 |
| 30 | B2: G-EDF+EDFNet | 22.00 ± 7.79 | 19.1 | 87.3 | 0.907 | 1349 |
| 30 | B3: CPF+CPNet | 53.20 ± 8.11 | 372.3 | 1225.4 | 0.926 | 2755 |
| 30 | B5: Static-CAE | 21.07 ± 9.50 | 15.9 | 58.6 | 0.916 | 2719 |
| 30 | P1-Core (a=0) | 20.00 ± 9.13 | 15.0 | 57.2 | 0.917 | 4053 |
| 30 | P1-Backlog (a=0.5) | 20.13 ± 9.15 | 15.0 | 57.2 | 0.917 | 4277 |
| 30 | P1-Backlog (a=1.0) | 20.13 ± 9.15 | 15.0 | 57.2 | 0.917 | 4331 |
| 30 | P2-Hybrid | 21.33 ± 7.85 | 18.6 | 85.5 | 0.908 | 4203 |
| 30 | P3-TimeHybrid | 20.00 ± 9.13 | 15.0 | 57.2 | 0.917 | 3975 |
| 60 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 2924 |
| 60 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 2914 |
| 60 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 6063 |
| 60 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 5858 |
| 60 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 8217 |
| 60 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 7850 |
| 60 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 8022 |
| 60 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 8814 |
| 60 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 8035 |
| 120 | B1: G-EDF+FIFO | 75.43 ± 6.17 | 342.7 | 712.6 | 0.974 | 8347 |
| 120 | B2: G-EDF+EDFNet | 61.63 ± 8.23 | 163.2 | 404.9 | 0.970 | 8518 |
| 120 | B3: CPF+CPNet | 70.67 ± 5.04 | 1830.5 | 6181.4 | 0.978 | 15705 |
| 120 | B5: Static-CAE | 63.80 ± 8.13 | 167.6 | 383.7 | 0.974 | 13824 |
| 120 | P1-Core (a=0) | 62.37 ± 8.49 | 162.5 | 373.4 | 0.974 | 19955 |
| 120 | P1-Backlog (a=0.5) | 62.40 ± 8.49 | 162.5 | 373.4 | 0.974 | 19557 |
| 120 | P1-Backlog (a=1.0) | 62.40 ± 8.49 | 162.5 | 373.4 | 0.974 | 19884 |
| 120 | P2-Hybrid | 60.93 ± 8.20 | 161.4 | 402.8 | 0.971 | 20151 |
| 120 | P3-TimeHybrid | 62.37 ± 8.49 | 162.0 | 375.1 | 0.974 | 20398 |
| 240 | B1: G-EDF+FIFO | 85.17 ± 4.51 | 629.1 | 1253.8 | 0.987 | 15623 |
| 240 | B2: G-EDF+EDFNet | 74.57 ± 7.19 | 323.2 | 722.7 | 0.984 | 16759 |
| 240 | B3: CPF+CPNet | 73.68 ± 3.89 | 3321.7 | 12515.3 | 0.988 | 29777 |
| 240 | B5: Static-CAE | 78.12 ± 6.43 | 332.6 | 715.1 | 0.985 | 25708 |
| 240 | P1-Core (a=0) | 76.57 ± 6.91 | 325.0 | 706.2 | 0.986 | 38255 |
| 240 | P1-Backlog (a=0.5) | 76.57 ± 6.91 | 325.0 | 706.2 | 0.986 | 37953 |
| 240 | P1-Backlog (a=1.0) | 76.57 ± 6.91 | 325.0 | 706.2 | 0.986 | 36806 |
| 240 | P2-Hybrid | 74.52 ± 7.12 | 321.9 | 722.2 | 0.984 | 38714 |
| 240 | P3-TimeHybrid | 76.57 ± 6.91 | 322.2 | 710.8 | 0.986 | 37497 |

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
| 1 | 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 5480 |
| 1 | 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 13271 |
| 1 | 1 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 13335 |
| 1 | 2 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 5627 |
| 1 | 2 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 13200 |
| 1 | 2 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 13100 |
| 1 | 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 5796 |
| 1 | 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 13238 |
| 1 | 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 13592 |
| 1 | 8 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 5576 |
| 1 | 8 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 12980 |
| 1 | 8 | P2-Hybrid | 97.47 ± 0.54 | 7125.6 | 0.996 | 12803 |
| 4 | 1 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 4172 |
| 4 | 1 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 11349 |
| 4 | 1 | P2-Hybrid | 11.27 ± 4.39 | 10.9 | 0.882 | 11922 |
| 4 | 2 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 4486 |
| 4 | 2 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 13553 |
| 4 | 2 | P2-Hybrid | 7.53 ± 4.18 | 8.2 | 0.888 | 14472 |
| 4 | 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5548 |
| 4 | 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 15015 |
| 4 | 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 15660 |
| 4 | 8 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5602 |
| 4 | 8 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 14059 |
| 4 | 8 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 14489 |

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
