# Milestone 9 Empirical Experiment Summary

> **Methodological Note:** All results below are empirical simulation measurements across
> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`
> is the maximum observed tardiness, not a proven worst-case bound. Paired Wilcoxon signed-rank
> p-values use a two-sided tie-corrected normal approximation (`p = 1.0` when all paired diffs are 0).

## A_CCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.1 | B1: G-EDF+FIFO | 0.07 ± 0.13 | 0.0 | 0.253 | 4323 |
| 0.1 | B2: G-EDF+EDFNet | 0.07 ± 0.13 | 0.0 | 0.254 | 4423 |
| 0.1 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.254 | 8631 |
| 0.1 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.254 | 9145 |
| 0.1 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.254 | 12111 |
| 0.1 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.254 | 11952 |
| 0.1 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.254 | 12384 |
| 0.1 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.254 | 12440 |
| 0.1 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.254 | 13177 |
| 1.0 | B1: G-EDF+FIFO | 98.40 ± 0.44 | 6788.2 | 0.993 | 9151 |
| 1.0 | B2: G-EDF+EDFNet | 96.27 ± 0.60 | 3865.1 | 0.988 | 7178 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 9619.7 | 0.994 | 15058 |
| 1.0 | B5: Static-CAE | 99.00 ± 0.42 | 4140.7 | 0.993 | 14384 |
| 1.0 | P1-Core (a=0) | 98.73 ± 0.43 | 4090.8 | 0.993 | 18916 |
| 1.0 | P1-Backlog (a=0.5) | 98.73 ± 0.43 | 4090.8 | 0.993 | 18793 |
| 1.0 | P1-Backlog (a=1.0) | 98.73 ± 0.43 | 4090.8 | 0.993 | 20134 |
| 1.0 | P2-Hybrid | 96.33 ± 0.65 | 3866.0 | 0.989 | 20307 |
| 1.0 | P3-TimeHybrid | 97.53 ± 0.60 | 3870.5 | 0.993 | 18590 |
| 3.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30107.7 | 0.998 | 9577 |
| 3.0 | B2: G-EDF+EDFNet | 98.00 ± 0.38 | 16864.1 | 0.997 | 8939 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 34469.9 | 0.998 | 17276 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 19225.9 | 0.998 | 15321 |
| 3.0 | P1-Core (a=0) | 100.00 ± 0.00 | 18893.3 | 0.998 | 20814 |
| 3.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 18893.3 | 0.998 | 20591 |
| 3.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 18893.3 | 0.998 | 18912 |
| 3.0 | P2-Hybrid | 98.33 ± 0.50 | 16867.1 | 0.997 | 18672 |
| 3.0 | P3-TimeHybrid | 98.07 ± 0.41 | 16864.8 | 0.997 | 19899 |
| 5.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 53649.9 | 0.999 | 8899 |
| 5.0 | B2: G-EDF+EDFNet | 98.13 ± 0.44 | 29725.5 | 0.999 | 8194 |
| 5.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 59286.3 | 0.999 | 14584 |
| 5.0 | B5: Static-CAE | 100.00 ± 0.00 | 35931.5 | 0.999 | 14038 |
| 5.0 | P1-Core (a=0) | 100.00 ± 0.00 | 35100.6 | 0.999 | 18340 |
| 5.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 35100.6 | 0.999 | 18035 |
| 5.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 35100.6 | 0.999 | 18316 |
| 5.0 | P2-Hybrid | 98.20 ± 0.46 | 29726.4 | 0.999 | 17950 |
| 5.0 | P3-TimeHybrid | 98.13 ± 0.44 | 29725.5 | 0.999 | 17527 |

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

| target_u | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.4 | B1: G-EDF+FIFO | 97.53 ± 0.54 | 7462.8 | 0.995 | 5475 |
| 0.4 | B2: G-EDF+EDFNet | 95.87 ± 0.63 | 4314.8 | 0.993 | 5192 |
| 0.4 | B3: CPF+CPNet | 99.27 ± 0.38 | 12887.1 | 0.995 | 10498 |
| 0.4 | B5: Static-CAE | 97.53 ± 0.54 | 4514.8 | 0.995 | 10157 |
| 0.4 | P1-Core (a=0) | 97.27 ± 0.68 | 4471.3 | 0.995 | 13547 |
| 0.4 | P1-Backlog (a=0.5) | 97.27 ± 0.68 | 4471.3 | 0.995 | 12965 |
| 0.4 | P1-Backlog (a=1.0) | 97.27 ± 0.68 | 4471.3 | 0.995 | 12829 |
| 0.4 | P2-Hybrid | 96.00 ± 0.75 | 4315.1 | 0.994 | 12821 |
| 0.4 | P3-TimeHybrid | 96.60 ± 0.74 | 4317.6 | 0.995 | 12790 |
| 0.7 | B1: G-EDF+FIFO | 99.07 ± 0.38 | 11592.3 | 0.996 | 7713 |
| 0.7 | B2: G-EDF+EDFNet | 96.60 ± 0.44 | 6584.3 | 0.993 | 7252 |
| 0.7 | B3: CPF+CPNet | 100.00 ± 0.00 | 15306.8 | 0.996 | 13576 |
| 0.7 | B5: Static-CAE | 99.67 ± 0.33 | 7077.0 | 0.996 | 12381 |
| 0.7 | P1-Core (a=0) | 99.53 ± 0.35 | 6994.7 | 0.996 | 16631 |
| 0.7 | P1-Backlog (a=0.5) | 99.53 ± 0.35 | 6994.7 | 0.996 | 16119 |
| 0.7 | P1-Backlog (a=1.0) | 99.53 ± 0.35 | 6994.7 | 0.996 | 15785 |
| 0.7 | P2-Hybrid | 96.73 ± 0.44 | 6585.2 | 0.994 | 16082 |
| 0.7 | P3-TimeHybrid | 96.93 ± 0.45 | 6587.6 | 0.995 | 16931 |
| 0.95 | B1: G-EDF+FIFO | 99.93 ± 0.13 | 13076.8 | 0.996 | 4915 |
| 0.95 | B2: G-EDF+EDFNet | 97.47 ± 0.50 | 7380.5 | 0.992 | 4509 |
| 0.95 | B3: CPF+CPNet | 100.00 ± 0.00 | 16115.6 | 0.996 | 7777 |
| 0.95 | B5: Static-CAE | 99.93 ± 0.13 | 8110.8 | 0.996 | 7169 |
| 0.95 | P1-Core (a=0) | 99.87 ± 0.18 | 7997.8 | 0.996 | 10336 |
| 0.95 | P1-Backlog (a=0.5) | 99.87 ± 0.18 | 7997.8 | 0.996 | 10318 |
| 0.95 | P1-Backlog (a=1.0) | 99.87 ± 0.18 | 7997.8 | 0.996 | 9832 |
| 0.95 | P2-Hybrid | 97.33 ± 0.57 | 7382.3 | 0.994 | 9725 |
| 0.95 | P3-TimeHybrid | 97.67 ± 0.46 | 7384.3 | 0.995 | 9841 |
| 1.15 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 13813.1 | 0.996 | 4296 |
| 1.15 | B2: G-EDF+EDFNet | 97.67 ± 0.53 | 7762.6 | 0.992 | 3890 |
| 1.15 | B3: CPF+CPNet | 100.00 ± 0.00 | 16509.5 | 0.996 | 7080 |
| 1.15 | B5: Static-CAE | 100.00 ± 0.00 | 8678.5 | 0.996 | 6874 |
| 1.15 | P1-Core (a=0) | 99.93 ± 0.13 | 8543.7 | 0.996 | 9604 |
| 1.15 | P1-Backlog (a=0.5) | 99.93 ± 0.13 | 8543.7 | 0.996 | 9474 |
| 1.15 | P1-Backlog (a=1.0) | 99.93 ± 0.13 | 8543.7 | 0.996 | 8934 |
| 1.15 | P2-Hybrid | 97.73 ± 0.53 | 7764.3 | 0.995 | 9700 |
| 1.15 | P3-TimeHybrid | 97.80 ± 0.41 | 7767.0 | 0.995 | 9401 |
| 1.3 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14223.2 | 0.996 | 4970 |
| 1.3 | B2: G-EDF+EDFNet | 97.53 ± 0.54 | 7970.7 | 0.992 | 4764 |
| 1.3 | B3: CPF+CPNet | 100.00 ± 0.00 | 16725.3 | 0.996 | 8345 |
| 1.3 | B5: Static-CAE | 100.00 ± 0.00 | 9020.9 | 0.996 | 7999 |
| 1.3 | P1-Core (a=0) | 100.00 ± 0.00 | 8871.6 | 0.996 | 10789 |
| 1.3 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 8871.6 | 0.996 | 10317 |
| 1.3 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 8871.6 | 0.996 | 10048 |
| 1.3 | P2-Hybrid | 97.67 ± 0.53 | 7972.6 | 0.994 | 9938 |
| 1.3 | P3-TimeHybrid | 97.87 ± 0.40 | 7974.5 | 0.996 | 10078 |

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

| branch_asymmetry | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 11863.7 | 0.995 | 5308 |
| 1.0 | B2: G-EDF+EDFNet | 98.67 ± 0.27 | 7111.8 | 0.995 | 4891 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 15147.4 | 0.996 | 9042 |
| 1.0 | B5: Static-CAE | 100.00 ± 0.00 | 7625.2 | 0.995 | 8280 |
| 1.0 | P1-Core (a=0) | 100.00 ± 0.00 | 7625.2 | 0.995 | 11172 |
| 1.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 7625.2 | 0.995 | 10925 |
| 1.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 7625.2 | 0.995 | 11392 |
| 1.0 | P2-Hybrid | 98.67 ± 0.27 | 7113.0 | 0.995 | 11384 |
| 1.0 | P3-TimeHybrid | 99.20 ± 0.33 | 7120.6 | 0.995 | 11590 |
| 3.0 | B1: G-EDF+FIFO | 99.87 ± 0.18 | 11314.6 | 0.995 | 4872 |
| 3.0 | B2: G-EDF+EDFNet | 97.47 ± 0.33 | 6482.6 | 0.993 | 4727 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 13911.0 | 0.996 | 8620 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 6988.6 | 0.995 | 7948 |
| 3.0 | P1-Core (a=0) | 99.80 ± 0.22 | 6922.3 | 0.995 | 11089 |
| 3.0 | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 6922.3 | 0.995 | 10214 |
| 3.0 | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 6922.3 | 0.995 | 10361 |
| 3.0 | P2-Hybrid | 97.40 ± 0.33 | 6483.8 | 0.994 | 10408 |
| 3.0 | P3-TimeHybrid | 97.87 ± 0.35 | 6489.4 | 0.995 | 10499 |
| 10.0 | B1: G-EDF+FIFO | 99.13 ± 0.33 | 16568.9 | 0.997 | 4311 |
| 10.0 | B2: G-EDF+EDFNet | 97.00 ± 0.71 | 9259.1 | 0.991 | 4054 |
| 10.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 21083.5 | 0.997 | 7451 |
| 10.0 | B5: Static-CAE | 99.93 ± 0.13 | 10219.8 | 0.997 | 7371 |
| 10.0 | P1-Core (a=0) | 99.60 ± 0.39 | 10047.3 | 0.997 | 9372 |
| 10.0 | P1-Backlog (a=0.5) | 99.60 ± 0.39 | 10047.3 | 0.997 | 8792 |
| 10.0 | P1-Backlog (a=1.0) | 99.60 ± 0.39 | 10047.3 | 0.997 | 9283 |
| 10.0 | P2-Hybrid | 96.93 ± 0.70 | 9260.4 | 0.993 | 8695 |
| 10.0 | P3-TimeHybrid | 97.07 ± 0.71 | 9261.2 | 0.994 | 9228 |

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

| num_cores | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 97.67 ± 0.46 | 8017.8 | 0.995 | 4225 |
| 2 | B2: G-EDF+EDFNet | 96.07 ± 0.62 | 4626.4 | 0.993 | 3670 |
| 2 | B3: CPF+CPNet | 99.67 ± 0.27 | 13273.4 | 0.996 | 6906 |
| 2 | B5: Static-CAE | 97.80 ± 0.45 | 4852.6 | 0.995 | 6310 |
| 2 | P1-Core (a=0) | 97.53 ± 0.57 | 4805.4 | 0.995 | 9011 |
| 2 | P1-Backlog (a=0.5) | 97.60 ± 0.57 | 4805.4 | 0.995 | 9003 |
| 2 | P1-Backlog (a=1.0) | 97.60 ± 0.57 | 4805.5 | 0.995 | 8972 |
| 2 | P2-Hybrid | 96.07 ± 0.65 | 4626.2 | 0.994 | 9170 |
| 2 | P3-TimeHybrid | 96.93 ± 0.64 | 4628.8 | 0.995 | 9083 |
| 4 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 4934 |
| 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 4672 |
| 4 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 0.996 | 8485 |
| 4 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 8057 |
| 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 11331 |
| 4 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 0.996 | 10850 |
| 4 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 10811 |
| 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 11255 |
| 4 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 0.995 | 11060 |
| 8 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14969.1 | 0.996 | 3956 |
| 8 | B2: G-EDF+EDFNet | 97.40 ± 0.43 | 8340.0 | 0.992 | 3820 |
| 8 | B3: CPF+CPNet | 100.00 ± 0.00 | 17114.8 | 0.996 | 6736 |
| 8 | B5: Static-CAE | 100.00 ± 0.00 | 9753.0 | 0.996 | 6453 |
| 8 | P1-Core (a=0) | 100.00 ± 0.00 | 9560.5 | 0.996 | 8442 |
| 8 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 9560.5 | 0.996 | 8662 |
| 8 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 9560.5 | 0.996 | 8680 |
| 8 | P2-Hybrid | 97.47 ± 0.43 | 8341.7 | 0.994 | 8560 |
| 8 | P3-TimeHybrid | 97.80 ± 0.49 | 8344.0 | 0.996 | 9033 |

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

| correlated | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 96.40 ± 1.17 | 3679.8 | 0.991 | 1635 |
| 0 | B2: G-EDF+EDFNet | 94.13 ± 1.40 | 2470.7 | 0.987 | 1637 |
| 0 | B3: CPF+CPNet | 98.87 ± 0.62 | 5030.1 | 0.992 | 3657 |
| 0 | B5: Static-CAE | 97.87 ± 1.02 | 2788.8 | 0.990 | 3533 |
| 0 | P1-Core (a=0) | 97.87 ± 1.02 | 2788.8 | 0.990 | 5114 |
| 0 | P1-Backlog (a=0.5) | 97.87 ± 1.02 | 2788.8 | 0.990 | 5194 |
| 0 | P1-Backlog (a=1.0) | 97.87 ± 1.02 | 2788.8 | 0.990 | 5090 |
| 0 | P2-Hybrid | 94.73 ± 1.33 | 2472.2 | 0.988 | 5116 |
| 0 | P3-TimeHybrid | 96.60 ± 1.23 | 2476.3 | 0.990 | 5342 |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 4469 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 4141 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 0.996 | 7524 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 7236 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 9578 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 0.996 | 10027 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 9674 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 9979 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 0.995 | 9868 |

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

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.25 | B1: G-EDF+FIFO | 0.00 ± 0.00 | 0.0 | 0.596 | 2640 |
| 0.25 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 0.0 | 0.595 | 2497 |
| 0.25 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.596 | 4843 |
| 0.25 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.596 | 4746 |
| 0.25 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.596 | 7018 |
| 0.25 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.596 | 7095 |
| 0.25 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.596 | 6952 |
| 0.25 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.596 | 6971 |
| 0.25 | P3-TimeHybrid | 0.00 ± 0.00 | 0.0 | 0.596 | 7162 |
| 0.4 | B1: G-EDF+FIFO | 29.60 ± 8.95 | 40.2 | 0.924 | 2839 |
| 0.4 | B2: G-EDF+EDFNet | 12.00 ± 6.45 | 11.1 | 0.919 | 2815 |
| 0.4 | B3: CPF+CPNet | 41.00 ± 7.01 | 402.1 | 0.932 | 5564 |
| 0.4 | B5: Static-CAE | 11.13 ± 6.99 | 9.7 | 0.928 | 5334 |
| 0.4 | P1-Core (a=0) | 10.33 ± 6.95 | 9.0 | 0.927 | 7477 |
| 0.4 | P1-Backlog (a=0.5) | 10.33 ± 6.95 | 9.0 | 0.927 | 7508 |
| 0.4 | P1-Backlog (a=1.0) | 10.33 ± 6.95 | 9.0 | 0.927 | 7739 |
| 0.4 | P2-Hybrid | 11.53 ± 6.29 | 10.9 | 0.920 | 7928 |
| 0.4 | P3-TimeHybrid | 10.33 ± 6.95 | 9.0 | 0.927 | 7953 |
| 0.55 | B1: G-EDF+FIFO | 91.73 ± 1.57 | 1331.8 | 0.982 | 3780 |
| 0.55 | B2: G-EDF+EDFNet | 84.67 ± 2.65 | 698.5 | 0.969 | 3720 |
| 0.55 | B3: CPF+CPNet | 97.60 ± 0.87 | 3586.5 | 0.983 | 7071 |
| 0.55 | B5: Static-CAE | 88.47 ± 2.33 | 747.6 | 0.979 | 6323 |
| 0.55 | P1-Core (a=0) | 87.60 ± 2.61 | 733.4 | 0.979 | 8663 |
| 0.55 | P1-Backlog (a=0.5) | 87.60 ± 2.61 | 733.4 | 0.979 | 8793 |
| 0.55 | P1-Backlog (a=1.0) | 87.60 ± 2.61 | 733.5 | 0.979 | 8804 |
| 0.55 | P2-Hybrid | 84.60 ± 2.60 | 698.4 | 0.970 | 9325 |
| 0.55 | P3-TimeHybrid | 87.60 ± 2.61 | 704.8 | 0.980 | 9065 |
| 0.7 | B1: G-EDF+FIFO | 95.80 ± 0.82 | 2964.6 | 0.988 | 4422 |
| 0.7 | B2: G-EDF+EDFNet | 90.73 ± 1.32 | 1638.3 | 0.979 | 4373 |
| 0.7 | B3: CPF+CPNet | 99.13 ± 0.43 | 5530.8 | 0.989 | 8041 |
| 0.7 | B5: Static-CAE | 94.13 ± 1.21 | 1743.4 | 0.987 | 7794 |
| 0.7 | P1-Core (a=0) | 93.00 ± 1.36 | 1719.5 | 0.987 | 10191 |
| 0.7 | P1-Backlog (a=0.5) | 93.00 ± 1.36 | 1719.5 | 0.987 | 9914 |
| 0.7 | P1-Backlog (a=1.0) | 93.00 ± 1.36 | 1719.5 | 0.987 | 9959 |
| 0.7 | P2-Hybrid | 90.80 ± 1.34 | 1638.0 | 0.980 | 10089 |
| 0.7 | P3-TimeHybrid | 92.00 ± 1.16 | 1641.7 | 0.987 | 10699 |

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

| comm_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| AlwaysNetwork | B1: G-EDF+FIFO | 99.53 ± 0.30 | 12584.5 | 0.996 | 5189 |
| AlwaysNetwork | B2: G-EDF+EDFNet | 97.60 ± 0.57 | 7121.7 | 0.992 | 4662 |
| AlwaysNetwork | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.3 | 0.996 | 8722 |
| AlwaysNetwork | B5: Static-CAE | 99.93 ± 0.13 | 7761.9 | 0.996 | 8085 |
| AlwaysNetwork | P1-Core (a=0) | 99.80 ± 0.22 | 7662.1 | 0.996 | 10751 |
| AlwaysNetwork | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 7662.3 | 0.996 | 10864 |
| AlwaysNetwork | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 7662.8 | 0.996 | 10990 |
| AlwaysNetwork | P2-Hybrid | 97.60 ± 0.57 | 7123.2 | 0.994 | 10766 |
| AlwaysNetwork | P3-TimeHybrid | 97.60 ± 0.54 | 7125.1 | 0.995 | 11298 |
| LocalityAware | B1: G-EDF+FIFO | 79.40 ± 1.25 | 604.2 | 0.982 | 3217 |
| LocalityAware | B2: G-EDF+EDFNet | 68.00 ± 1.47 | 326.0 | 0.979 | 2988 |
| LocalityAware | B3: CPF+CPNet | 66.20 ± 1.80 | 1414.5 | 0.984 | 6109 |
| LocalityAware | B5: Static-CAE | 69.40 ± 1.48 | 339.9 | 0.980 | 5577 |
| LocalityAware | P1-Core (a=0) | 69.40 ± 1.48 | 339.9 | 0.980 | 8126 |
| LocalityAware | P1-Backlog (a=0.5) | 69.47 ± 1.47 | 340.2 | 0.980 | 8683 |
| LocalityAware | P1-Backlog (a=1.0) | 69.93 ± 1.65 | 340.9 | 0.980 | 8464 |
| LocalityAware | P2-Hybrid | 68.07 ± 1.46 | 326.2 | 0.980 | 8459 |
| LocalityAware | P3-TimeHybrid | 68.40 ± 1.38 | 326.8 | 0.980 | 8380 |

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

| num_channels | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 4958 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 4792 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 0.996 | 9757 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 7998 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 10615 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 0.996 | 10323 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 10906 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 10670 |
| 1 | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 0.995 | 10856 |
| 2 | B1: G-EDF+FIFO | 97.07 ± 0.74 | 3780.3 | 0.986 | 5405 |
| 2 | B2: G-EDF+EDFNet | 92.20 ± 0.82 | 2119.6 | 0.970 | 5149 |
| 2 | B3: CPF+CPNet | 99.60 ± 0.34 | 6338.1 | 0.989 | 10484 |
| 2 | B5: Static-CAE | 96.67 ± 0.94 | 2321.4 | 0.986 | 9107 |
| 2 | P1-Core (a=0) | 95.80 ± 1.00 | 2274.1 | 0.986 | 12454 |
| 2 | P1-Backlog (a=0.5) | 95.80 ± 1.00 | 2274.1 | 0.986 | 12435 |
| 2 | P1-Backlog (a=1.0) | 95.80 ± 1.00 | 2274.1 | 0.986 | 12252 |
| 2 | P2-Hybrid | 91.93 ± 0.94 | 2120.1 | 0.979 | 12389 |
| 2 | P3-TimeHybrid | 94.07 ± 1.07 | 2123.0 | 0.985 | 12583 |
| 4 | B1: G-EDF+FIFO | 22.33 ± 7.61 | 28.3 | 0.886 | 3480 |
| 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 3595 |
| 4 | B3: CPF+CPNet | 29.33 ± 8.00 | 280.8 | 0.896 | 7140 |
| 4 | B5: Static-CAE | 5.80 ± 5.45 | 5.0 | 0.892 | 6876 |
| 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 9473 |
| 4 | P1-Backlog (a=0.5) | 5.07 ± 5.28 | 4.1 | 0.893 | 9744 |
| 4 | P1-Backlog (a=1.0) | 5.27 ± 5.26 | 4.3 | 0.893 | 9421 |
| 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 9839 |
| 4 | P3-TimeHybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 9800 |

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

| exec_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| NonPreemptive | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 3433 |
| NonPreemptive | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 3384 |
| NonPreemptive | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 0.959 | 6592 |
| NonPreemptive | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 6130 |
| NonPreemptive | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 8861 |
| NonPreemptive | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 0.953 | 8252 |
| NonPreemptive | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 0.953 | 8354 |
| NonPreemptive | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 8741 |
| NonPreemptive | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 0.953 | 8896 |
| Preemptive | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 0.949 | 3651 |
| Preemptive | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 0.940 | 3569 |
| Preemptive | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 0.959 | 6962 |
| Preemptive | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 0.952 | 6808 |
| Preemptive | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 0.952 | 9427 |
| Preemptive | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 0.952 | 9654 |
| Preemptive | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 0.952 | 9620 |
| Preemptive | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 0.941 | 9847 |
| Preemptive | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 0.952 | 9424 |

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

| ctx_switch_us | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 0.949 | 3139 |
| 0 | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 0.940 | 2929 |
| 0 | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 0.959 | 5566 |
| 0 | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 0.952 | 5371 |
| 0 | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 0.952 | 7581 |
| 0 | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 0.952 | 7675 |
| 0 | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 0.952 | 7799 |
| 0 | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 0.941 | 7952 |
| 0 | P3-TimeHybrid | 42.33 ± 11.52 | 65.5 | 0.952 | 7840 |
| 5 | B1: G-EDF+FIFO | 59.27 ± 9.64 | 161.7 | 0.949 | 3111 |
| 5 | B2: G-EDF+EDFNet | 41.07 ± 10.23 | 67.8 | 0.940 | 2892 |
| 5 | B3: CPF+CPNet | 63.87 ± 6.63 | 884.4 | 0.959 | 6098 |
| 5 | B5: Static-CAE | 43.87 ± 11.42 | 68.6 | 0.952 | 5488 |
| 5 | P1-Core (a=0) | 42.67 ± 11.57 | 66.0 | 0.952 | 8229 |
| 5 | P1-Backlog (a=0.5) | 42.73 ± 11.55 | 66.0 | 0.952 | 7969 |
| 5 | P1-Backlog (a=1.0) | 42.73 ± 11.55 | 66.1 | 0.952 | 7806 |
| 5 | P2-Hybrid | 40.80 ± 10.52 | 67.2 | 0.941 | 8267 |
| 5 | P3-TimeHybrid | 42.67 ± 11.57 | 66.0 | 0.952 | 7855 |
| 15 | B1: G-EDF+FIFO | 59.33 ± 9.81 | 162.1 | 0.949 | 3025 |
| 15 | B2: G-EDF+EDFNet | 42.73 ± 10.15 | 70.3 | 0.940 | 3094 |
| 15 | B3: CPF+CPNet | 64.53 ± 6.73 | 884.7 | 0.959 | 6181 |
| 15 | B5: Static-CAE | 44.47 ± 11.40 | 69.8 | 0.951 | 5558 |
| 15 | P1-Core (a=0) | 43.20 ± 11.49 | 67.7 | 0.952 | 8148 |
| 15 | P1-Backlog (a=0.5) | 43.27 ± 11.53 | 67.7 | 0.952 | 8286 |
| 15 | P1-Backlog (a=1.0) | 43.33 ± 11.53 | 67.8 | 0.952 | 8250 |
| 15 | P2-Hybrid | 42.00 ± 10.62 | 69.0 | 0.941 | 8413 |
| 15 | P3-TimeHybrid | 43.20 ± 11.49 | 67.7 | 0.952 | 8182 |
| 30 | B1: G-EDF+FIFO | 62.20 ± 8.99 | 170.4 | 0.947 | 3051 |
| 30 | B2: G-EDF+EDFNet | 46.47 ± 9.83 | 76.8 | 0.938 | 2921 |
| 30 | B3: CPF+CPNet | 64.80 ± 6.96 | 878.8 | 0.958 | 5729 |
| 30 | B5: Static-CAE | 47.00 ± 11.28 | 74.9 | 0.951 | 5440 |
| 30 | P1-Core (a=0) | 45.20 ± 11.45 | 71.6 | 0.951 | 7943 |
| 30 | P1-Backlog (a=0.5) | 45.27 ± 11.47 | 71.7 | 0.951 | 7812 |
| 30 | P1-Backlog (a=1.0) | 45.73 ± 11.40 | 73.4 | 0.951 | 7820 |
| 30 | P2-Hybrid | 46.13 ± 9.97 | 76.3 | 0.938 | 7942 |
| 30 | P3-TimeHybrid | 45.20 ± 11.45 | 71.6 | 0.951 | 7988 |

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

| actual_min_ratio | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.5 | B1: G-EDF+FIFO | 51.73 ± 10.58 | 135.5 | 0.958 | 2651 |
| 0.5 | B2: G-EDF+EDFNet | 33.33 ± 10.08 | 49.0 | 0.948 | 2743 |
| 0.5 | B3: CPF+CPNet | 63.33 ± 6.35 | 877.7 | 0.964 | 5196 |
| 0.5 | B5: Static-CAE | 38.53 ± 11.50 | 56.2 | 0.958 | 4890 |
| 0.5 | P1-Core (a=0) | 37.00 ± 11.29 | 52.9 | 0.959 | 7182 |
| 0.5 | P1-Backlog (a=0.5) | 37.00 ± 11.29 | 52.9 | 0.959 | 6885 |
| 0.5 | P1-Backlog (a=1.0) | 37.00 ± 11.29 | 52.9 | 0.959 | 6890 |
| 0.5 | P2-Hybrid | 33.27 ± 10.10 | 49.2 | 0.949 | 7434 |
| 0.5 | P3-TimeHybrid | 37.00 ± 11.29 | 52.8 | 0.959 | 7210 |
| 0.7 | B1: G-EDF+FIFO | 55.27 ± 10.25 | 145.7 | 0.955 | 3121 |
| 0.7 | B2: G-EDF+EDFNet | 38.00 ± 10.28 | 57.2 | 0.945 | 3032 |
| 0.7 | B3: CPF+CPNet | 63.73 ± 6.18 | 899.3 | 0.962 | 6103 |
| 0.7 | B5: Static-CAE | 40.87 ± 11.49 | 61.2 | 0.956 | 5830 |
| 0.7 | P1-Core (a=0) | 39.33 ± 11.39 | 57.9 | 0.956 | 8228 |
| 0.7 | P1-Backlog (a=0.5) | 39.33 ± 11.39 | 57.8 | 0.956 | 7836 |
| 0.7 | P1-Backlog (a=1.0) | 39.33 ± 11.39 | 57.8 | 0.956 | 8228 |
| 0.7 | P2-Hybrid | 36.80 ± 10.30 | 56.2 | 0.947 | 8046 |
| 0.7 | P3-TimeHybrid | 39.33 ± 11.39 | 57.9 | 0.956 | 7893 |
| 1.0 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 2884 |
| 1.0 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 2692 |
| 1.0 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 0.959 | 5154 |
| 1.0 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 5116 |
| 1.0 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 7133 |
| 1.0 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 0.953 | 7472 |
| 1.0 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 0.953 | 6969 |
| 1.0 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 7581 |
| 1.0 | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 0.953 | 7848 |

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

| rand_branches | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 0.898 | 3985 |
| 2 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 0.898 | 4100 |
| 2 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 0.903 | 9422 |
| 2 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 0.902 | 9031 |
| 2 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 0.902 | 16256 |
| 2 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 0.902 | 16286 |
| 2 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 0.902 | 16858 |
| 2 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 0.898 | 17417 |
| 2 | P3-TimeHybrid | 11.20 ± 6.95 | 10.1 | 0.902 | 17136 |
| 3 | B1: G-EDF+FIFO | 63.93 ± 8.89 | 197.6 | 0.949 | 4566 |
| 3 | B2: G-EDF+EDFNet | 43.40 ± 10.70 | 61.5 | 0.948 | 4635 |
| 3 | B3: CPF+CPNet | 53.20 ± 6.36 | 583.2 | 0.959 | 10288 |
| 3 | B5: Static-CAE | 39.40 ± 11.04 | 54.5 | 0.956 | 10349 |
| 3 | P1-Core (a=0) | 38.93 ± 10.97 | 50.9 | 0.956 | 18983 |
| 3 | P1-Backlog (a=0.5) | 38.93 ± 10.97 | 50.9 | 0.956 | 19575 |
| 3 | P1-Backlog (a=1.0) | 38.87 ± 10.95 | 50.9 | 0.956 | 18392 |
| 3 | P2-Hybrid | 42.20 ± 10.43 | 60.8 | 0.949 | 17988 |
| 3 | P3-TimeHybrid | 38.93 ± 10.97 | 50.9 | 0.956 | 18827 |
| 4 | B1: G-EDF+FIFO | 63.00 ± 8.81 | 186.3 | 0.949 | 4609 |
| 4 | B2: G-EDF+EDFNet | 42.80 ± 10.69 | 55.3 | 0.948 | 4745 |
| 4 | B3: CPF+CPNet | 51.27 ± 6.25 | 527.8 | 0.959 | 10992 |
| 4 | B5: Static-CAE | 38.40 ± 11.81 | 48.8 | 0.956 | 11330 |
| 4 | P1-Core (a=0) | 37.07 ± 11.75 | 45.2 | 0.957 | 21563 |
| 4 | P1-Backlog (a=0.5) | 37.13 ± 11.75 | 45.2 | 0.957 | 19985 |
| 4 | P1-Backlog (a=1.0) | 37.07 ± 11.73 | 45.2 | 0.957 | 20756 |
| 4 | P2-Hybrid | 42.27 ± 10.37 | 54.6 | 0.949 | 20462 |
| 4 | P3-TimeHybrid | 37.07 ± 11.75 | 45.2 | 0.957 | 20150 |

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

## M_HybridThreshold (varying `num_channels`, `hybrid_threshold`)

| q | k/ch | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 3768 |
| 1 | 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 8832 |
| 1 | 1 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 8830 |
| 1 | 2 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6065 |
| 1 | 2 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 15730 |
| 1 | 2 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 14806 |
| 1 | 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6473 |
| 1 | 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 15825 |
| 1 | 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 17397 |
| 1 | 8 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6966 |
| 1 | 8 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 17121 |
| 1 | 8 | P2-Hybrid | 97.47 ± 0.54 | 7125.6 | 0.996 | 16529 |
| 4 | 1 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5360 |
| 4 | 1 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 15135 |
| 4 | 1 | P2-Hybrid | 11.27 ± 4.39 | 10.9 | 0.882 | 15769 |
| 4 | 2 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 4839 |
| 4 | 2 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 13427 |
| 4 | 2 | P2-Hybrid | 7.53 ± 4.18 | 8.2 | 0.888 | 14581 |
| 4 | 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 4697 |
| 4 | 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 13570 |
| 4 | 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 13555 |
| 4 | 8 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 4978 |
| 4 | 8 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 13976 |
| 4 | 8 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 13479 |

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
| 0.4 | Homogeneous | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 3370 |
| 0.4 | Homogeneous | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 3296 |
| 0.4 | Homogeneous | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 6421 |
| 0.4 | Homogeneous | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 8704 |
| 0.4 | Homogeneous | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 9180 |
| 0.4 | Homogeneous | P3-TimeHybrid | 42.93 ± 11.59 | 66.1 | 0.953 | 8627 |
| 0.4 | BigLITTLE | B1: G-EDF+FIFO | 56.27 ± 9.95 | 151.2 | 0.956 | 2683 |
| 0.4 | BigLITTLE | B2: G-EDF+EDFNet | 40.73 ± 10.07 | 63.3 | 0.947 | 2735 |
| 0.4 | BigLITTLE | B5: Static-CAE | 46.67 ± 11.28 | 72.4 | 0.956 | 5157 |
| 0.4 | BigLITTLE | P1-Core (a=0) | 45.20 ± 11.17 | 68.7 | 0.955 | 7022 |
| 0.4 | BigLITTLE | P2-Hybrid | 41.00 ± 10.61 | 63.8 | 0.946 | 7089 |
| 0.4 | BigLITTLE | P3-TimeHybrid | 45.20 ± 11.17 | 68.7 | 0.955 | 7260 |
| 1.5 | Homogeneous | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 3774 |
| 1.5 | Homogeneous | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 3633 |
| 1.5 | Homogeneous | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 6357 |
| 1.5 | Homogeneous | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 8499 |
| 1.5 | Homogeneous | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 8225 |
| 1.5 | Homogeneous | P3-TimeHybrid | 97.40 ± 0.50 | 7123.1 | 0.995 | 8467 |
| 1.5 | BigLITTLE | B1: G-EDF+FIFO | 99.33 ± 0.33 | 12556.8 | 0.997 | 4040 |
| 1.5 | BigLITTLE | B2: G-EDF+EDFNet | 96.80 ± 0.53 | 7080.9 | 0.995 | 3755 |
| 1.5 | BigLITTLE | B5: Static-CAE | 99.87 ± 0.18 | 7733.0 | 0.997 | 6273 |
| 1.5 | BigLITTLE | P1-Core (a=0) | 99.73 ± 0.24 | 7633.2 | 0.997 | 9311 |
| 1.5 | BigLITTLE | P2-Hybrid | 96.87 ± 0.54 | 7083.0 | 0.997 | 8561 |
| 1.5 | BigLITTLE | P3-TimeHybrid | 97.07 ± 0.47 | 7086.2 | 0.997 | 8339 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `CCR=0.4,BigLITTLE`: -1.47 pp ± 1.36 pp (wins=14, ties=4, losses=7, p=0.07527)
- `CCR=1.5,Homogeneous`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)
- `CCR=1.5,BigLITTLE`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)

**Paired `P3-TimeHybrid - P2-Hybrid` ΔDMR (negative = first better):**
- `CCR=0.4,Homogeneous`: +1.93 pp ± 1.96 pp (wins=8, ties=4, losses=13, p=0.1301)
- `CCR=0.4,BigLITTLE`: +4.20 pp ± 1.57 pp (wins=2, ties=2, losses=21, p=0.0003299)
- `CCR=1.5,Homogeneous`: +0.13 pp ± 0.32 pp (wins=2, ties=19, losses=4, p=0.8316)
- `CCR=1.5,BigLITTLE`: +0.20 pp ± 0.29 pp (wins=1, ties=20, losses=4, p=0.2207)
