# Milestone 9 Empirical Experiment Summary

> **Methodological Note:** All results below are empirical simulation measurements across
> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`
> is the maximum observed tardiness, not a proven worst-case bound. Paired Wilcoxon signed-rank
> p-values use a two-sided tie-corrected normal approximation (`p = 1.0` when all paired diffs are 0).

## A_CCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | P95 Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 0.1 | B1: G-EDF+FIFO | 0.07 ± 0.13 | 0.0 | 0.0 | 0.253 | 6459 |
| 0.1 | B2: G-EDF+EDFNet | 0.07 ± 0.13 | 0.0 | 0.0 | 0.254 | 6206 |
| 0.1 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 12724 |
| 0.1 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 11865 |
| 0.1 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 17964 |
| 0.1 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 18163 |
| 0.1 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 18294 |
| 0.1 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 17773 |
| 0.1 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.254 | 18402 |
| 1.0 | B1: G-EDF+FIFO | 98.40 ± 0.44 | 6788.2 | 8814.0 | 0.993 | 8198 |
| 1.0 | B2: G-EDF+EDFNet | 96.27 ± 0.60 | 3865.1 | 7505.0 | 0.988 | 7712 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 9619.7 | 12069.6 | 0.994 | 14312 |
| 1.0 | B5: Static-CAE | 99.00 ± 0.42 | 4140.7 | 7755.7 | 0.993 | 12771 |
| 1.0 | P1-Core (a=0) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 18060 |
| 1.0 | P1-Backlog (a=0.5) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 17801 |
| 1.0 | P1-Backlog (a=1.0) | 98.73 ± 0.43 | 4090.8 | 7727.9 | 0.993 | 17145 |
| 1.0 | P2-Hybrid | 96.33 ± 0.65 | 3866.0 | 7507.4 | 0.989 | 18474 |
| 1.0 | P3-TimeHybrid | 97.53 ± 0.60 | 3870.5 | 7572.2 | 0.993 | 18359 |
| 3.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30107.7 | 34002.0 | 0.998 | 9776 |
| 3.0 | B2: G-EDF+EDFNet | 98.00 ± 0.38 | 16864.1 | 32237.0 | 0.997 | 8677 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 34469.9 | 37942.1 | 0.998 | 15581 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 19225.9 | 33647.9 | 0.998 | 15150 |
| 3.0 | P1-Core (a=0) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 21390 |
| 3.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 20887 |
| 3.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 18893.3 | 33625.4 | 0.998 | 20986 |
| 3.0 | P2-Hybrid | 98.33 ± 0.50 | 16867.1 | 32237.0 | 0.997 | 20621 |
| 3.0 | P3-TimeHybrid | 98.07 ± 0.41 | 16864.8 | 32237.0 | 0.997 | 20451 |
| 5.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 53649.9 | 59999.6 | 0.999 | 10378 |
| 5.0 | B2: G-EDF+EDFNet | 98.13 ± 0.44 | 29725.5 | 56835.1 | 0.999 | 9093 |
| 5.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 59286.3 | 63932.6 | 0.999 | 17081 |
| 5.0 | B5: Static-CAE | 100.00 ± 0.00 | 35931.5 | 59661.8 | 0.999 | 14770 |
| 5.0 | P1-Core (a=0) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 20364 |
| 5.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 20311 |
| 5.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 35100.6 | 59641.2 | 0.999 | 19376 |
| 5.0 | P2-Hybrid | 98.20 ± 0.46 | 29726.4 | 56835.1 | 0.999 | 19713 |
| 5.0 | P3-TimeHybrid | 98.13 ± 0.44 | 29725.5 | 56835.1 | 0.999 | 20413 |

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
| 0.4 | B1: G-EDF+FIFO | 97.53 ± 0.54 | 7462.8 | 10643.2 | 0.995 | 8533 |
| 0.4 | B2: G-EDF+EDFNet | 95.87 ± 0.63 | 4314.8 | 8396.8 | 0.993 | 7794 |
| 0.4 | B3: CPF+CPNet | 99.27 ± 0.38 | 12887.1 | 17878.2 | 0.995 | 14329 |
| 0.4 | B5: Static-CAE | 97.53 ± 0.54 | 4514.8 | 8573.6 | 0.995 | 12953 |
| 0.4 | P1-Core (a=0) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 18255 |
| 0.4 | P1-Backlog (a=0.5) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 18649 |
| 0.4 | P1-Backlog (a=1.0) | 97.27 ± 0.68 | 4471.3 | 8537.8 | 0.995 | 18968 |
| 0.4 | P2-Hybrid | 96.00 ± 0.75 | 4315.1 | 8396.7 | 0.994 | 19518 |
| 0.4 | P3-TimeHybrid | 96.60 ± 0.74 | 4317.6 | 8396.7 | 0.995 | 18528 |
| 0.7 | B1: G-EDF+FIFO | 99.07 ± 0.38 | 11592.3 | 14370.8 | 0.996 | 9487 |
| 0.7 | B2: G-EDF+EDFNet | 96.60 ± 0.44 | 6584.3 | 12716.4 | 0.993 | 8739 |
| 0.7 | B3: CPF+CPNet | 100.00 ± 0.00 | 15306.8 | 18421.4 | 0.996 | 16799 |
| 0.7 | B5: Static-CAE | 99.67 ± 0.33 | 7077.0 | 13138.3 | 0.996 | 15228 |
| 0.7 | P1-Core (a=0) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 21486 |
| 0.7 | P1-Backlog (a=0.5) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 20845 |
| 0.7 | P1-Backlog (a=1.0) | 99.53 ± 0.35 | 6994.7 | 13096.6 | 0.996 | 20126 |
| 0.7 | P2-Hybrid | 96.73 ± 0.44 | 6585.2 | 12716.4 | 0.994 | 19726 |
| 0.7 | P3-TimeHybrid | 96.93 ± 0.45 | 6587.6 | 12716.4 | 0.995 | 20562 |
| 0.95 | B1: G-EDF+FIFO | 99.93 ± 0.13 | 13076.8 | 15355.5 | 0.996 | 9198 |
| 0.95 | B2: G-EDF+EDFNet | 97.47 ± 0.50 | 7380.5 | 14216.2 | 0.992 | 8716 |
| 0.95 | B3: CPF+CPNet | 100.00 ± 0.00 | 16115.6 | 18591.5 | 0.996 | 15426 |
| 0.95 | B5: Static-CAE | 99.93 ± 0.13 | 8110.8 | 14740.5 | 0.996 | 14866 |
| 0.95 | P1-Core (a=0) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 20268 |
| 0.95 | P1-Backlog (a=0.5) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 19894 |
| 0.95 | P1-Backlog (a=1.0) | 99.87 ± 0.18 | 7997.8 | 14714.2 | 0.996 | 18878 |
| 0.95 | P2-Hybrid | 97.33 ± 0.57 | 7382.3 | 14216.2 | 0.994 | 18850 |
| 0.95 | P3-TimeHybrid | 97.67 ± 0.46 | 7384.3 | 14216.2 | 0.995 | 19389 |
| 1.15 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 13813.1 | 15856.9 | 0.996 | 10161 |
| 1.15 | B2: G-EDF+EDFNet | 97.67 ± 0.53 | 7762.6 | 14945.7 | 0.992 | 9248 |
| 1.15 | B3: CPF+CPNet | 100.00 ± 0.00 | 16509.5 | 18698.8 | 0.996 | 15919 |
| 1.15 | B5: Static-CAE | 100.00 ± 0.00 | 8678.5 | 15518.9 | 0.996 | 15114 |
| 1.15 | P1-Core (a=0) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 21692 |
| 1.15 | P1-Backlog (a=0.5) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 21426 |
| 1.15 | P1-Backlog (a=1.0) | 99.93 ± 0.13 | 8543.7 | 15507.7 | 0.996 | 21397 |
| 1.15 | P2-Hybrid | 97.73 ± 0.53 | 7764.3 | 14945.7 | 0.995 | 21026 |
| 1.15 | P3-TimeHybrid | 97.80 ± 0.41 | 7767.0 | 14945.7 | 0.995 | 20897 |
| 1.3 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14223.2 | 16201.8 | 0.996 | 10596 |
| 1.3 | B2: G-EDF+EDFNet | 97.53 ± 0.54 | 7970.7 | 15329.2 | 0.992 | 9912 |
| 1.3 | B3: CPF+CPNet | 100.00 ± 0.00 | 16725.3 | 18758.6 | 0.996 | 17652 |
| 1.3 | B5: Static-CAE | 100.00 ± 0.00 | 9020.9 | 15947.8 | 0.996 | 16247 |
| 1.3 | P1-Core (a=0) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 23014 |
| 1.3 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 21643 |
| 1.3 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 8871.6 | 15936.5 | 0.996 | 22118 |
| 1.3 | P2-Hybrid | 97.67 ± 0.53 | 7972.6 | 15329.2 | 0.994 | 22717 |
| 1.3 | P3-TimeHybrid | 97.87 ± 0.40 | 7974.5 | 15329.2 | 0.996 | 21794 |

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
| 1.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 11863.7 | 14208.0 | 0.995 | 10810 |
| 1.0 | B2: G-EDF+EDFNet | 98.67 ± 0.27 | 7111.8 | 13549.5 | 0.995 | 9431 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 15147.4 | 16948.3 | 0.996 | 17510 |
| 1.0 | B5: Static-CAE | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 16450 |
| 1.0 | P1-Core (a=0) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 23076 |
| 1.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 22130 |
| 1.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 7625.2 | 14008.3 | 0.995 | 21679 |
| 1.0 | P2-Hybrid | 98.67 ± 0.27 | 7113.0 | 13549.5 | 0.995 | 21996 |
| 1.0 | P3-TimeHybrid | 99.20 ± 0.33 | 7120.6 | 13549.5 | 0.995 | 23335 |
| 3.0 | B1: G-EDF+FIFO | 99.87 ± 0.18 | 11314.6 | 13451.9 | 0.995 | 9630 |
| 3.0 | B2: G-EDF+EDFNet | 97.47 ± 0.33 | 6482.6 | 12460.7 | 0.993 | 9021 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 13911.0 | 16345.4 | 0.996 | 17370 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 6988.6 | 12853.6 | 0.995 | 14731 |
| 3.0 | P1-Core (a=0) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 21386 |
| 3.0 | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 20426 |
| 3.0 | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 6922.3 | 12839.8 | 0.995 | 21569 |
| 3.0 | P2-Hybrid | 97.40 ± 0.33 | 6483.8 | 12460.7 | 0.994 | 20901 |
| 3.0 | P3-TimeHybrid | 97.87 ± 0.35 | 6489.4 | 12460.7 | 0.995 | 21440 |
| 10.0 | B1: G-EDF+FIFO | 99.13 ± 0.33 | 16568.9 | 19930.4 | 0.997 | 8406 |
| 10.0 | B2: G-EDF+EDFNet | 97.00 ± 0.71 | 9259.1 | 17873.9 | 0.991 | 8390 |
| 10.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 21083.5 | 24799.6 | 0.997 | 15836 |
| 10.0 | B5: Static-CAE | 99.93 ± 0.13 | 10219.8 | 18610.8 | 0.997 | 13392 |
| 10.0 | P1-Core (a=0) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 19476 |
| 10.0 | P1-Backlog (a=0.5) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 18501 |
| 10.0 | P1-Backlog (a=1.0) | 99.60 ± 0.39 | 10047.3 | 18554.9 | 0.997 | 18072 |
| 10.0 | P2-Hybrid | 96.93 ± 0.70 | 9260.4 | 17873.9 | 0.993 | 18311 |
| 10.0 | P3-TimeHybrid | 97.07 ± 0.71 | 9261.2 | 17873.9 | 0.994 | 18187 |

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
| 2 | B1: G-EDF+FIFO | 97.67 ± 0.46 | 8017.8 | 11229.6 | 0.995 | 8447 |
| 2 | B2: G-EDF+EDFNet | 96.07 ± 0.62 | 4626.4 | 8981.0 | 0.993 | 7883 |
| 2 | B3: CPF+CPNet | 99.67 ± 0.27 | 13273.4 | 18001.4 | 0.996 | 14070 |
| 2 | B5: Static-CAE | 97.80 ± 0.45 | 4852.6 | 9201.6 | 0.995 | 13074 |
| 2 | P1-Core (a=0) | 97.53 ± 0.57 | 4805.4 | 9158.5 | 0.995 | 19606 |
| 2 | P1-Backlog (a=0.5) | 97.60 ± 0.57 | 4805.4 | 9158.5 | 0.995 | 18997 |
| 2 | P1-Backlog (a=1.0) | 97.60 ± 0.57 | 4805.5 | 9158.5 | 0.995 | 18679 |
| 2 | P2-Hybrid | 96.07 ± 0.65 | 4626.2 | 8980.4 | 0.994 | 18397 |
| 2 | P3-TimeHybrid | 96.93 ± 0.64 | 4628.8 | 8980.4 | 0.995 | 20065 |
| 4 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 9315 |
| 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 8323 |
| 4 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 15837 |
| 4 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 14147 |
| 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 21003 |
| 4 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 20317 |
| 4 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 20421 |
| 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 20190 |
| 4 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 19457 |
| 8 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14969.1 | 16883.3 | 0.996 | 8962 |
| 8 | B2: G-EDF+EDFNet | 97.40 ± 0.43 | 8340.0 | 16027.5 | 0.992 | 8057 |
| 8 | B3: CPF+CPNet | 100.00 ± 0.00 | 17114.8 | 18873.9 | 0.996 | 15426 |
| 8 | B5: Static-CAE | 100.00 ± 0.00 | 9753.0 | 16727.8 | 0.996 | 14075 |
| 8 | P1-Core (a=0) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 18541 |
| 8 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 19361 |
| 8 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 9560.5 | 16721.6 | 0.996 | 18818 |
| 8 | P2-Hybrid | 97.47 ± 0.43 | 8341.7 | 16027.5 | 0.994 | 18420 |
| 8 | P3-TimeHybrid | 97.80 ± 0.49 | 8344.0 | 16027.5 | 0.996 | 18128 |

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
| 0 | B1: G-EDF+FIFO | 96.40 ± 1.17 | 3679.8 | 5139.7 | 0.991 | 3608 |
| 0 | B2: G-EDF+EDFNet | 94.13 ± 1.40 | 2470.7 | 4953.6 | 0.987 | 4074 |
| 0 | B3: CPF+CPNet | 98.87 ± 0.62 | 5030.1 | 7243.3 | 0.992 | 8205 |
| 0 | B5: Static-CAE | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 7608 |
| 0 | P1-Core (a=0) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 11442 |
| 0 | P1-Backlog (a=0.5) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 10961 |
| 0 | P1-Backlog (a=1.0) | 97.87 ± 1.02 | 2788.8 | 5097.2 | 0.990 | 11425 |
| 0 | P2-Hybrid | 94.73 ± 1.33 | 2472.2 | 4965.2 | 0.988 | 10926 |
| 0 | P3-TimeHybrid | 96.60 ± 1.23 | 2476.3 | 4998.2 | 0.990 | 11263 |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 8727 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 8634 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 14423 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 13576 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 18667 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 18897 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 19040 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 18900 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 19838 |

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
| 0.25 | B1: G-EDF+FIFO | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 5601 |
| 0.25 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.595 | 5241 |
| 0.25 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 9915 |
| 0.25 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 9644 |
| 0.25 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 14253 |
| 0.25 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 14354 |
| 0.25 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 14974 |
| 0.25 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 15389 |
| 0.25 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.0 | 0.596 | 15271 |
| 0.4 | B1: G-EDF+FIFO | 29.60 ± 8.95 | 40.2 | 137.9 | 0.924 | 5758 |
| 0.4 | B2: G-EDF+EDFNet | 12.00 ± 6.45 | 11.1 | 43.3 | 0.919 | 6151 |
| 0.4 | B3: CPF+CPNet | 41.00 ± 7.01 | 402.1 | 1680.4 | 0.932 | 11637 |
| 0.4 | B5: Static-CAE | 11.13 ± 6.99 | 9.7 | 35.4 | 0.928 | 11383 |
| 0.4 | P1-Core (a=0) | 10.33 ± 6.95 | 9.0 | 32.4 | 0.927 | 16273 |
| 0.4 | P1-Backlog (a=0.5) | 10.33 ± 6.95 | 9.0 | 32.8 | 0.927 | 16060 |
| 0.4 | P1-Backlog (a=1.0) | 10.33 ± 6.95 | 9.0 | 32.8 | 0.927 | 16342 |
| 0.4 | P2-Hybrid | 11.53 ± 6.29 | 10.9 | 41.4 | 0.920 | 17559 |
| 0.4 | P3-TimeHybrid | 10.33 ± 6.95 | 9.0 | 32.4 | 0.927 | 16983 |
| 0.55 | B1: G-EDF+FIFO | 91.73 ± 1.57 | 1331.8 | 2258.5 | 0.982 | 6547 |
| 0.55 | B2: G-EDF+EDFNet | 84.67 ± 2.65 | 698.5 | 1516.4 | 0.969 | 6327 |
| 0.55 | B3: CPF+CPNet | 97.60 ± 0.87 | 3586.5 | 5985.9 | 0.983 | 12848 |
| 0.55 | B5: Static-CAE | 88.47 ± 2.33 | 747.6 | 1573.9 | 0.979 | 11508 |
| 0.55 | P1-Core (a=0) | 87.60 ± 2.61 | 733.4 | 1561.9 | 0.979 | 16282 |
| 0.55 | P1-Backlog (a=0.5) | 87.60 ± 2.61 | 733.4 | 1561.9 | 0.979 | 16387 |
| 0.55 | P1-Backlog (a=1.0) | 87.60 ± 2.61 | 733.5 | 1561.9 | 0.979 | 15772 |
| 0.55 | P2-Hybrid | 84.60 ± 2.60 | 698.4 | 1516.8 | 0.970 | 16633 |
| 0.55 | P3-TimeHybrid | 87.60 ± 2.61 | 704.8 | 1561.2 | 0.980 | 16983 |
| 0.7 | B1: G-EDF+FIFO | 95.80 ± 0.82 | 2964.6 | 4396.8 | 0.988 | 7979 |
| 0.7 | B2: G-EDF+EDFNet | 90.73 ± 1.32 | 1638.3 | 3346.4 | 0.979 | 7725 |
| 0.7 | B3: CPF+CPNet | 99.13 ± 0.43 | 5530.8 | 8001.9 | 0.989 | 14832 |
| 0.7 | B5: Static-CAE | 94.13 ± 1.21 | 1743.4 | 3466.3 | 0.987 | 12966 |
| 0.7 | P1-Core (a=0) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 18887 |
| 0.7 | P1-Backlog (a=0.5) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 18097 |
| 0.7 | P1-Backlog (a=1.0) | 93.00 ± 1.36 | 1719.5 | 3451.9 | 0.987 | 17572 |
| 0.7 | P2-Hybrid | 90.80 ± 1.34 | 1638.0 | 3350.4 | 0.980 | 18329 |
| 0.7 | P3-TimeHybrid | 92.00 ± 1.16 | 1641.7 | 3451.5 | 0.987 | 18923 |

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
| AlwaysNetwork | B1: G-EDF+FIFO | 99.53 ± 0.30 | 12584.5 | 15051.6 | 0.996 | 9796 |
| AlwaysNetwork | B2: G-EDF+EDFNet | 97.60 ± 0.57 | 7121.7 | 13749.7 | 0.992 | 9434 |
| AlwaysNetwork | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.3 | 18529.8 | 0.996 | 16793 |
| AlwaysNetwork | B5: Static-CAE | 99.93 ± 0.13 | 7761.9 | 14217.1 | 0.996 | 15793 |
| AlwaysNetwork | P1-Core (a=0) | 99.80 ± 0.22 | 7662.1 | 14191.0 | 0.996 | 21060 |
| AlwaysNetwork | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 7662.3 | 14191.0 | 0.996 | 20444 |
| AlwaysNetwork | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 7662.8 | 14191.0 | 0.996 | 20501 |
| AlwaysNetwork | P2-Hybrid | 97.60 ± 0.57 | 7123.2 | 13749.7 | 0.994 | 20016 |
| AlwaysNetwork | P3-TimeHybrid | 97.60 ± 0.54 | 7125.1 | 13749.7 | 0.995 | 20452 |
| LocalityAware | B1: G-EDF+FIFO | 79.40 ± 1.25 | 604.2 | 1266.0 | 0.982 | 6870 |
| LocalityAware | B2: G-EDF+EDFNet | 68.00 ± 1.47 | 326.0 | 846.0 | 0.979 | 6219 |
| LocalityAware | B3: CPF+CPNet | 66.20 ± 1.80 | 1414.5 | 4498.6 | 0.984 | 13170 |
| LocalityAware | B5: Static-CAE | 69.40 ± 1.48 | 339.9 | 862.1 | 0.980 | 11632 |
| LocalityAware | P1-Core (a=0) | 69.40 ± 1.48 | 339.9 | 862.1 | 0.980 | 17154 |
| LocalityAware | P1-Backlog (a=0.5) | 69.47 ± 1.47 | 340.2 | 862.1 | 0.980 | 17353 |
| LocalityAware | P1-Backlog (a=1.0) | 69.93 ± 1.65 | 340.9 | 862.1 | 0.980 | 17572 |
| LocalityAware | P2-Hybrid | 68.07 ± 1.46 | 326.2 | 847.4 | 0.980 | 17707 |
| LocalityAware | P3-TimeHybrid | 68.40 ± 1.38 | 326.8 | 858.7 | 0.980 | 18359 |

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
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 15050.9 | 0.996 | 9101 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 13747.1 | 0.992 | 8416 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 18529.8 | 0.996 | 15115 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 14216.3 | 0.996 | 14941 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 19890 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 19372 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 14189.6 | 0.996 | 19520 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 13747.1 | 0.994 | 19003 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 13747.1 | 0.995 | 19283 |
| 2 | B1: G-EDF+FIFO | 97.07 ± 0.74 | 3780.3 | 5348.0 | 0.986 | 7663 |
| 2 | B2: G-EDF+EDFNet | 92.20 ± 0.82 | 2119.6 | 4278.7 | 0.970 | 7174 |
| 2 | B3: CPF+CPNet | 99.60 ± 0.34 | 6338.1 | 8702.7 | 0.989 | 13725 |
| 2 | B5: Static-CAE | 96.67 ± 0.94 | 2321.4 | 4409.3 | 0.986 | 12589 |
| 2 | P1-Core (a=0) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 17680 |
| 2 | P1-Backlog (a=0.5) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 16765 |
| 2 | P1-Backlog (a=1.0) | 95.80 ± 1.00 | 2274.1 | 4395.8 | 0.986 | 17511 |
| 2 | P2-Hybrid | 91.93 ± 0.94 | 2120.1 | 4319.7 | 0.979 | 17333 |
| 2 | P3-TimeHybrid | 94.07 ± 1.07 | 2123.0 | 4388.4 | 0.985 | 17235 |
| 4 | B1: G-EDF+FIFO | 22.33 ± 7.61 | 28.3 | 117.3 | 0.886 | 5561 |
| 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 61.6 | 0.881 | 5723 |
| 4 | B3: CPF+CPNet | 29.33 ± 8.00 | 280.8 | 1243.2 | 0.896 | 10922 |
| 4 | B5: Static-CAE | 5.80 ± 5.45 | 5.0 | 18.4 | 0.892 | 10474 |
| 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 15.3 | 0.893 | 15070 |
| 4 | P1-Backlog (a=0.5) | 5.07 ± 5.28 | 4.1 | 15.5 | 0.893 | 14116 |
| 4 | P1-Backlog (a=1.0) | 5.27 ± 5.26 | 4.3 | 15.6 | 0.893 | 14551 |
| 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 17.2 | 0.893 | 14931 |
| 4 | P3-TimeHybrid | 5.13 ± 5.27 | 4.1 | 15.3 | 0.893 | 14795 |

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
| NonPreemptive | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 5678 |
| NonPreemptive | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 5665 |
| NonPreemptive | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 10800 |
| NonPreemptive | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 9945 |
| NonPreemptive | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 14762 |
| NonPreemptive | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 14548 |
| NonPreemptive | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 14647 |
| NonPreemptive | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 15077 |
| NonPreemptive | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 14639 |
| Preemptive | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 380.1 | 0.949 | 6563 |
| Preemptive | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 206.8 | 0.940 | 6563 |
| Preemptive | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 2722.5 | 0.959 | 12342 |
| Preemptive | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 182.8 | 0.952 | 11682 |
| Preemptive | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 16912 |
| Preemptive | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 17191 |
| Preemptive | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 16575 |
| Preemptive | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 202.0 | 0.941 | 17348 |
| Preemptive | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 17622 |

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
| 0 | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 380.1 | 0.949 | 5536 |
| 0 | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 206.8 | 0.940 | 5449 |
| 0 | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 2722.5 | 0.959 | 10869 |
| 0 | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 182.8 | 0.952 | 9815 |
| 0 | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 14649 |
| 0 | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 14073 |
| 0 | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 180.2 | 0.952 | 14456 |
| 0 | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 202.0 | 0.941 | 14788 |
| 0 | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 180.0 | 0.952 | 14905 |
| 5 | B1: G-EDF+FIFO | 59.27 ± 9.64 | 161.7 | 381.4 | 0.949 | 5752 |
| 5 | B2: G-EDF+EDFNet | 41.07 ± 10.23 | 67.8 | 207.1 | 0.940 | 5593 |
| 5 | B3: CPF+CPNet | 63.87 ± 6.63 | 884.4 | 2688.6 | 0.959 | 11539 |
| 5 | B5: Static-CAE | 43.87 ± 11.42 | 68.6 | 183.0 | 0.952 | 10007 |
| 5 | P1-Core (a=0) | 42.67 ± 11.57 | 66.0 | 180.7 | 0.952 | 15659 |
| 5 | P1-Backlog (a=0.5) | 42.73 ± 11.55 | 66.0 | 181.0 | 0.952 | 16017 |
| 5 | P1-Backlog (a=1.0) | 42.73 ± 11.55 | 66.1 | 181.0 | 0.952 | 16913 |
| 5 | P2-Hybrid | 40.80 ± 10.52 | 67.2 | 201.6 | 0.941 | 16354 |
| 5 | P3-TimeHybrid | 42.67 ± 11.57 | 66.0 | 180.7 | 0.952 | 16617 |
| 15 | B1: G-EDF+FIFO | 59.33 ± 9.81 | 162.1 | 384.6 | 0.949 | 5304 |
| 15 | B2: G-EDF+EDFNet | 42.73 ± 10.15 | 70.3 | 214.6 | 0.940 | 5471 |
| 15 | B3: CPF+CPNet | 64.53 ± 6.73 | 884.7 | 2715.4 | 0.959 | 10630 |
| 15 | B5: Static-CAE | 44.47 ± 11.40 | 69.8 | 184.5 | 0.951 | 9700 |
| 15 | P1-Core (a=0) | 43.20 ± 11.49 | 67.7 | 183.0 | 0.952 | 13775 |
| 15 | P1-Backlog (a=0.5) | 43.27 ± 11.53 | 67.7 | 183.2 | 0.952 | 14509 |
| 15 | P1-Backlog (a=1.0) | 43.33 ± 11.53 | 67.8 | 183.3 | 0.952 | 13732 |
| 15 | P2-Hybrid | 42.00 ± 10.62 | 69.0 | 208.2 | 0.941 | 14094 |
| 15 | P3-TimeHybrid | 43.20 ± 11.49 | 67.7 | 183.0 | 0.952 | 14243 |
| 30 | B1: G-EDF+FIFO | 62.20 ± 8.99 | 170.4 | 398.8 | 0.947 | 5184 |
| 30 | B2: G-EDF+EDFNet | 46.47 ± 9.83 | 76.8 | 228.7 | 0.938 | 5051 |
| 30 | B3: CPF+CPNet | 64.80 ± 6.96 | 878.8 | 2698.4 | 0.958 | 10010 |
| 30 | B5: Static-CAE | 47.00 ± 11.28 | 74.9 | 195.0 | 0.951 | 8974 |
| 30 | P1-Core (a=0) | 45.20 ± 11.45 | 71.6 | 189.4 | 0.951 | 13421 |
| 30 | P1-Backlog (a=0.5) | 45.27 ± 11.47 | 71.7 | 189.4 | 0.951 | 13153 |
| 30 | P1-Backlog (a=1.0) | 45.73 ± 11.40 | 73.4 | 193.6 | 0.951 | 13731 |
| 30 | P2-Hybrid | 46.13 ± 9.97 | 76.3 | 230.9 | 0.938 | 13387 |
| 30 | P3-TimeHybrid | 45.20 ± 11.45 | 71.6 | 189.4 | 0.951 | 13152 |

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
| 0.5 | B1: G-EDF+FIFO | 51.73 ± 10.58 | 135.5 | 336.0 | 0.958 | 4954 |
| 0.5 | B2: G-EDF+EDFNet | 33.33 ± 10.08 | 49.0 | 162.2 | 0.948 | 4711 |
| 0.5 | B3: CPF+CPNet | 63.33 ± 6.35 | 877.7 | 2744.9 | 0.964 | 9528 |
| 0.5 | B5: Static-CAE | 38.53 ± 11.50 | 56.2 | 159.1 | 0.958 | 8611 |
| 0.5 | P1-Core (a=0) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 13075 |
| 0.5 | P1-Backlog (a=0.5) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 13578 |
| 0.5 | P1-Backlog (a=1.0) | 37.00 ± 11.29 | 52.9 | 153.6 | 0.959 | 12781 |
| 0.5 | P2-Hybrid | 33.27 ± 10.10 | 49.2 | 163.3 | 0.949 | 12943 |
| 0.5 | P3-TimeHybrid | 37.00 ± 11.29 | 52.8 | 153.6 | 0.959 | 12952 |
| 0.7 | B1: G-EDF+FIFO | 55.27 ± 10.25 | 145.7 | 356.8 | 0.955 | 4683 |
| 0.7 | B2: G-EDF+EDFNet | 38.00 ± 10.28 | 57.2 | 181.9 | 0.945 | 4529 |
| 0.7 | B3: CPF+CPNet | 63.73 ± 6.18 | 899.3 | 2794.7 | 0.962 | 8730 |
| 0.7 | B5: Static-CAE | 40.87 ± 11.49 | 61.2 | 168.8 | 0.956 | 8517 |
| 0.7 | P1-Core (a=0) | 39.33 ± 11.39 | 57.9 | 164.0 | 0.956 | 12268 |
| 0.7 | P1-Backlog (a=0.5) | 39.33 ± 11.39 | 57.8 | 164.0 | 0.956 | 12064 |
| 0.7 | P1-Backlog (a=1.0) | 39.33 ± 11.39 | 57.8 | 164.0 | 0.956 | 11941 |
| 0.7 | P2-Hybrid | 36.80 ± 10.30 | 56.2 | 177.6 | 0.947 | 12132 |
| 0.7 | P3-TimeHybrid | 39.33 ± 11.39 | 57.9 | 164.0 | 0.956 | 12295 |
| 1.0 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 5248 |
| 1.0 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 4973 |
| 1.0 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 9799 |
| 1.0 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 9174 |
| 1.0 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 13390 |
| 1.0 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 12791 |
| 1.0 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 12871 |
| 1.0 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 13273 |
| 1.0 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 13812 |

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
| 2 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 274.6 | 0.898 | 7413 |
| 2 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 72.1 | 0.898 | 7144 |
| 2 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 1078.9 | 0.903 | 25465 |
| 2 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 43.7 | 0.902 | 24840 |
| 2 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 39.4 | 0.902 | 38461 |
| 2 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 39.4 | 0.902 | 40288 |
| 2 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 39.4 | 0.902 | 40064 |
| 2 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 71.6 | 0.898 | 38612 |
| 2 | P3-TimeHybrid | 11.20 ± 6.95 | 10.1 | 39.4 | 0.902 | 38365 |
| 3 | B1: G-EDF+FIFO | 63.93 ± 8.89 | 197.6 | 549.5 | 0.949 | 9298 |
| 3 | B2: G-EDF+EDFNet | 43.40 ± 10.70 | 61.5 | 182.2 | 0.948 | 10247 |
| 3 | B3: CPF+CPNet | 53.20 ± 6.36 | 583.2 | 2461.5 | 0.959 | 21990 |
| 3 | B5: Static-CAE | 39.40 ± 11.04 | 54.5 | 148.6 | 0.956 | 22215 |
| 3 | P1-Core (a=0) | 38.93 ± 10.97 | 50.9 | 141.4 | 0.956 | 39377 |
| 3 | P1-Backlog (a=0.5) | 38.93 ± 10.97 | 50.9 | 142.1 | 0.956 | 39114 |
| 3 | P1-Backlog (a=1.0) | 38.87 ± 10.95 | 50.9 | 142.1 | 0.956 | 38973 |
| 3 | P2-Hybrid | 42.20 ± 10.43 | 60.8 | 181.3 | 0.949 | 38456 |
| 3 | P3-TimeHybrid | 38.93 ± 10.97 | 50.9 | 141.4 | 0.956 | 43350 |
| 4 | B1: G-EDF+FIFO | 63.00 ± 8.81 | 186.3 | 510.0 | 0.949 | 15362 |
| 4 | B2: G-EDF+EDFNet | 42.80 ± 10.69 | 55.3 | 170.8 | 0.948 | 14562 |
| 4 | B3: CPF+CPNet | 51.27 ± 6.25 | 527.8 | 2287.9 | 0.959 | 36444 |
| 4 | B5: Static-CAE | 38.40 ± 11.81 | 48.8 | 131.3 | 0.956 | 33595 |
| 4 | P1-Core (a=0) | 37.07 ± 11.75 | 45.2 | 124.7 | 0.957 | 61889 |
| 4 | P1-Backlog (a=0.5) | 37.13 ± 11.75 | 45.2 | 124.7 | 0.957 | 62931 |
| 4 | P1-Backlog (a=1.0) | 37.07 ± 11.73 | 45.2 | 124.7 | 0.957 | 60914 |
| 4 | P2-Hybrid | 42.27 ± 10.37 | 54.6 | 168.1 | 0.949 | 63411 |
| 4 | P3-TimeHybrid | 37.07 ± 11.75 | 45.2 | 124.7 | 0.957 | 63758 |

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
| 0.0 | B1: G-EDF+FIFO | 49.80 ± 8.43 | 100.7 | 290.6 | 0.947 | 5305 |
| 0.0 | B2: G-EDF+EDFNet | 30.67 ± 8.21 | 39.1 | 141.9 | 0.941 | 5130 |
| 0.0 | B3: CPF+CPNet | 57.73 ± 6.21 | 634.5 | 2298.9 | 0.956 | 10443 |
| 0.0 | B5: Static-CAE | 30.20 ± 10.06 | 38.0 | 123.8 | 0.948 | 9869 |
| 0.0 | P1-Core (a=0) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 14463 |
| 0.0 | P1-Backlog (a=0.5) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 14141 |
| 0.0 | P1-Backlog (a=1.0) | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 14215 |
| 0.0 | P2-Hybrid | 29.80 ± 8.20 | 38.3 | 138.9 | 0.942 | 15141 |
| 0.0 | P3-TimeHybrid | 28.27 ± 9.62 | 36.1 | 120.8 | 0.948 | 14256 |
| 0.35 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 377.3 | 0.950 | 6100 |
| 0.35 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 204.4 | 0.940 | 6223 |
| 0.35 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 2725.6 | 0.959 | 11848 |
| 0.35 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 182.7 | 0.952 | 11648 |
| 0.35 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 15964 |
| 0.35 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 15591 |
| 0.35 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 179.8 | 0.953 | 15589 |
| 0.35 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 201.4 | 0.941 | 16265 |
| 0.35 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 179.8 | 0.953 | 16287 |
| 0.7 | B1: G-EDF+FIFO | 59.80 ± 9.69 | 162.6 | 385.2 | 0.948 | 5994 |
| 0.7 | B2: G-EDF+EDFNet | 42.87 ± 10.48 | 69.7 | 213.2 | 0.937 | 5837 |
| 0.7 | B3: CPF+CPNet | 64.40 ± 6.59 | 873.4 | 2730.4 | 0.956 | 11054 |
| 0.7 | B5: Static-CAE | 44.00 ± 11.75 | 69.4 | 183.2 | 0.949 | 10588 |
| 0.7 | P1-Core (a=0) | 43.07 ± 11.53 | 66.8 | 180.4 | 0.949 | 15563 |
| 0.7 | P1-Backlog (a=0.5) | 43.13 ± 11.51 | 66.8 | 180.4 | 0.949 | 14976 |
| 0.7 | P1-Backlog (a=1.0) | 43.13 ± 11.51 | 66.8 | 180.4 | 0.949 | 15240 |
| 0.7 | P2-Hybrid | 42.13 ± 10.40 | 69.1 | 212.0 | 0.938 | 15996 |
| 0.7 | P3-TimeHybrid | 43.07 ± 11.53 | 66.8 | 180.4 | 0.949 | 15725 |
| 0.95 | B1: G-EDF+FIFO | 59.87 ± 9.44 | 161.3 | 374.8 | 0.946 | 5582 |
| 0.95 | B2: G-EDF+EDFNet | 42.73 ± 10.32 | 69.1 | 212.3 | 0.935 | 5731 |
| 0.95 | B3: CPF+CPNet | 64.67 ± 6.69 | 877.7 | 2703.8 | 0.955 | 11406 |
| 0.95 | B5: Static-CAE | 44.00 ± 11.75 | 70.3 | 185.5 | 0.946 | 10741 |
| 0.95 | P1-Core (a=0) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 15665 |
| 0.95 | P1-Backlog (a=0.5) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 15402 |
| 0.95 | P1-Backlog (a=1.0) | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 15182 |
| 0.95 | P2-Hybrid | 42.07 ± 10.48 | 68.5 | 209.7 | 0.937 | 15390 |
| 0.95 | P3-TimeHybrid | 42.53 ± 11.60 | 67.1 | 182.1 | 0.947 | 15943 |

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

## M_HybridThreshold (varying `num_channels`, `hybrid_threshold`)

| q | k/ch | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 9777 |
| 1 | 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 23669 |
| 1 | 1 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 21454 |
| 1 | 2 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 10920 |
| 1 | 2 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 26144 |
| 1 | 2 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 26517 |
| 1 | 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 9225 |
| 1 | 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 21613 |
| 1 | 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 21905 |
| 1 | 8 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 11119 |
| 1 | 8 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 26844 |
| 1 | 8 | P2-Hybrid | 97.47 ± 0.54 | 7125.6 | 0.996 | 26596 |
| 4 | 1 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 8080 |
| 4 | 1 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 20439 |
| 4 | 1 | P2-Hybrid | 11.27 ± 4.39 | 10.9 | 0.882 | 22354 |
| 4 | 2 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 7108 |
| 4 | 2 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 21535 |
| 4 | 2 | P2-Hybrid | 7.53 ± 4.18 | 8.2 | 0.888 | 20739 |
| 4 | 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 6170 |
| 4 | 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 17365 |
| 4 | 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 17830 |
| 4 | 8 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 6867 |
| 4 | 8 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 17131 |
| 4 | 8 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 17600 |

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

| CCR | Profile | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 0.4 | Homogeneous | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 6597 |
| 0.4 | Homogeneous | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 6779 |
| 0.4 | Homogeneous | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 11818 |
| 0.4 | Homogeneous | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 17291 |
| 0.4 | Homogeneous | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 17348 |
| 0.4 | Homogeneous | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 0.953 | 16988 |
| 0.4 | Homogeneous | P4-Hetero | 42.93 ± 11.59 | 66.1 | 0.953 | 17296 |
| 0.4 | BigLITTLE | B1: G-EDF+FIFO | 56.27 ± 9.95 | 151.2 | 0.956 | 6664 |
| 0.4 | BigLITTLE | B2: G-EDF+EDFNet | 40.73 ± 10.07 | 63.3 | 0.947 | 6460 |
| 0.4 | BigLITTLE | B5: Static-CAE | 46.67 ± 11.28 | 72.4 | 0.956 | 12457 |
| 0.4 | BigLITTLE | P1-Core (a=0) | 45.20 ± 11.17 | 68.7 | 0.955 | 17697 |
| 0.4 | BigLITTLE | P2-Hybrid | 41.00 ± 10.61 | 63.8 | 0.946 | 17178 |
| 0.4 | BigLITTLE | P3-TimeHybrid | 45.20 ± 11.17 | 68.7 | 0.955 | 17893 |
| 0.4 | BigLITTLE | P4-Hetero | 48.40 ± 11.18 | 77.0 | 0.949 | 17986 |
| 1.5 | Homogeneous | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 7913 |
| 1.5 | Homogeneous | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 7670 |
| 1.5 | Homogeneous | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 12863 |
| 1.5 | Homogeneous | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 18595 |
| 1.5 | Homogeneous | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 17636 |
| 1.5 | Homogeneous | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 0.995 | 17747 |
| 1.5 | Homogeneous | P4-Hetero | 99.73 ± 0.24 | 7655.9 | 0.996 | 17739 |
| 1.5 | BigLITTLE | B1: G-EDF+FIFO | 99.33 ± 0.33 | 12556.8 | 0.997 | 8304 |
| 1.5 | BigLITTLE | B2: G-EDF+EDFNet | 96.80 ± 0.53 | 7080.9 | 0.995 | 7364 |
| 1.5 | BigLITTLE | B5: Static-CAE | 99.87 ± 0.18 | 7733.0 | 0.997 | 12586 |
| 1.5 | BigLITTLE | P1-Core (a=0) | 99.73 ± 0.24 | 7633.2 | 0.997 | 18464 |
| 1.5 | BigLITTLE | P2-Hybrid | 96.87 ± 0.54 | 7083.0 | 0.997 | 18166 |
| 1.5 | BigLITTLE | P3-TimeHybrid | 97.07 ± 0.47 | 7086.2 | 0.997 | 18131 |
| 1.5 | BigLITTLE | P4-Hetero | 99.93 ± 0.13 | 7703.3 | 0.994 | 17919 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `CCR=0.4,BigLITTLE`: -1.47 pp ± 1.36 pp (wins=14, ties=4, losses=7, p=0.07527)
- `CCR=1.5,Homogeneous`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `CCR=1.5,BigLITTLE`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)

**Paired `P4-Hetero - P1-Core` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `CCR=0.4,BigLITTLE`: +3.20 pp ± 1.94 pp (wins=5, ties=5, losses=15, p=0.005354)
- `CCR=1.5,Homogeneous`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `CCR=1.5,BigLITTLE`: +0.20 pp ± 0.29 pp (wins=1, ties=20, losses=4, p=0.1797)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)
- `CCR=0.4,BigLITTLE`: +4.20 pp ± 1.57 pp (wins=2, ties=2, losses=21, p=0.0003299)
- `CCR=1.5,Homogeneous`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)
- `CCR=1.5,BigLITTLE`: +0.20 pp ± 0.29 pp (wins=1, ties=20, losses=4, p=0.2207)
