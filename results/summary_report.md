# Milestone 9 Empirical Experiment Summary

> **Methodological Note:** All results below are empirical simulation measurements across
> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`
> is the maximum observed tardiness, not a proven worst-case bound. Paired Wilcoxon signed-rank
> p-values use a two-sided tie-corrected normal approximation (`p = 1.0` when all paired diffs are 0).

## A_CCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.1 | B1: G-EDF+FIFO | 0.07 ± 0.13 | 0.0 | 0.253 | 3880 |
| 0.1 | B2: G-EDF+EDFNet | 0.07 ± 0.13 | 0.0 | 0.254 | 4554 |
| 0.1 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.254 | 7243 |
| 0.1 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.254 | 7417 |
| 0.1 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.254 | 10269 |
| 0.1 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.254 | 10566 |
| 0.1 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.254 | 10738 |
| 0.1 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.254 | 11430 |
| 1.0 | B1: G-EDF+FIFO | 98.40 ± 0.44 | 6788.2 | 0.993 | 4037 |
| 1.0 | B2: G-EDF+EDFNet | 96.27 ± 0.60 | 3865.1 | 0.988 | 3571 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 9619.7 | 0.994 | 6656 |
| 1.0 | B5: Static-CAE | 99.00 ± 0.42 | 4140.7 | 0.993 | 6133 |
| 1.0 | P1-Core (a=0) | 98.73 ± 0.43 | 4090.8 | 0.993 | 8215 |
| 1.0 | P1-Backlog (a=0.5) | 98.73 ± 0.43 | 4090.8 | 0.993 | 8210 |
| 1.0 | P1-Backlog (a=1.0) | 98.73 ± 0.43 | 4090.8 | 0.993 | 8253 |
| 1.0 | P2-Hybrid | 96.33 ± 0.65 | 3866.0 | 0.989 | 8464 |
| 3.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30107.7 | 0.998 | 4615 |
| 3.0 | B2: G-EDF+EDFNet | 98.00 ± 0.38 | 16864.1 | 0.997 | 3913 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 34469.9 | 0.998 | 6996 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 19225.9 | 0.998 | 6687 |
| 3.0 | P1-Core (a=0) | 100.00 ± 0.00 | 18893.3 | 0.998 | 8642 |
| 3.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 18893.3 | 0.998 | 8481 |
| 3.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 18893.3 | 0.998 | 8821 |
| 3.0 | P2-Hybrid | 98.33 ± 0.50 | 16867.1 | 0.997 | 9382 |
| 5.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 53649.9 | 0.999 | 3979 |
| 5.0 | B2: G-EDF+EDFNet | 98.13 ± 0.44 | 29725.5 | 0.999 | 3469 |
| 5.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 59286.3 | 0.999 | 6593 |
| 5.0 | B5: Static-CAE | 100.00 ± 0.00 | 35931.5 | 0.999 | 6334 |
| 5.0 | P1-Core (a=0) | 100.00 ± 0.00 | 35100.6 | 0.999 | 8788 |
| 5.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 35100.6 | 0.999 | 8087 |
| 5.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 35100.6 | 0.999 | 7793 |
| 5.0 | P2-Hybrid | 98.20 ± 0.46 | 29726.4 | 0.999 | 8161 |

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

## B_Utilization (varying `target_u`)

| target_u | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.4 | B1: G-EDF+FIFO | 97.53 ± 0.54 | 7462.8 | 0.995 | 3391 |
| 0.4 | B2: G-EDF+EDFNet | 95.87 ± 0.63 | 4314.8 | 0.993 | 3168 |
| 0.4 | B3: CPF+CPNet | 99.27 ± 0.38 | 12887.1 | 0.995 | 6073 |
| 0.4 | B5: Static-CAE | 97.53 ± 0.54 | 4514.8 | 0.995 | 5314 |
| 0.4 | P1-Core (a=0) | 97.27 ± 0.68 | 4471.3 | 0.995 | 8042 |
| 0.4 | P1-Backlog (a=0.5) | 97.27 ± 0.68 | 4471.3 | 0.995 | 7484 |
| 0.4 | P1-Backlog (a=1.0) | 97.27 ± 0.68 | 4471.3 | 0.995 | 7784 |
| 0.4 | P2-Hybrid | 96.00 ± 0.75 | 4315.1 | 0.994 | 7907 |
| 0.7 | B1: G-EDF+FIFO | 99.07 ± 0.38 | 11592.3 | 0.996 | 3473 |
| 0.7 | B2: G-EDF+EDFNet | 96.60 ± 0.44 | 6584.3 | 0.993 | 3196 |
| 0.7 | B3: CPF+CPNet | 100.00 ± 0.00 | 15306.8 | 0.996 | 6486 |
| 0.7 | B5: Static-CAE | 99.67 ± 0.33 | 7077.0 | 0.996 | 5859 |
| 0.7 | P1-Core (a=0) | 99.53 ± 0.35 | 6994.7 | 0.996 | 8086 |
| 0.7 | P1-Backlog (a=0.5) | 99.53 ± 0.35 | 6994.7 | 0.996 | 8098 |
| 0.7 | P1-Backlog (a=1.0) | 99.53 ± 0.35 | 6994.7 | 0.996 | 7897 |
| 0.7 | P2-Hybrid | 96.73 ± 0.44 | 6585.2 | 0.994 | 7774 |
| 0.95 | B1: G-EDF+FIFO | 99.93 ± 0.13 | 13076.8 | 0.996 | 3806 |
| 0.95 | B2: G-EDF+EDFNet | 97.47 ± 0.50 | 7380.5 | 0.992 | 3555 |
| 0.95 | B3: CPF+CPNet | 100.00 ± 0.00 | 16115.6 | 0.996 | 6815 |
| 0.95 | B5: Static-CAE | 99.93 ± 0.13 | 8110.8 | 0.996 | 6340 |
| 0.95 | P1-Core (a=0) | 99.87 ± 0.18 | 7997.8 | 0.996 | 8362 |
| 0.95 | P1-Backlog (a=0.5) | 99.87 ± 0.18 | 7997.8 | 0.996 | 8842 |
| 0.95 | P1-Backlog (a=1.0) | 99.87 ± 0.18 | 7997.8 | 0.996 | 8377 |
| 0.95 | P2-Hybrid | 97.33 ± 0.57 | 7382.3 | 0.994 | 8820 |
| 1.15 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 13813.1 | 0.996 | 3826 |
| 1.15 | B2: G-EDF+EDFNet | 97.67 ± 0.53 | 7762.6 | 0.992 | 3661 |
| 1.15 | B3: CPF+CPNet | 100.00 ± 0.00 | 16509.5 | 0.996 | 6559 |
| 1.15 | B5: Static-CAE | 100.00 ± 0.00 | 8678.5 | 0.996 | 6359 |
| 1.15 | P1-Core (a=0) | 99.93 ± 0.13 | 8543.7 | 0.996 | 8348 |
| 1.15 | P1-Backlog (a=0.5) | 99.93 ± 0.13 | 8543.7 | 0.996 | 8370 |
| 1.15 | P1-Backlog (a=1.0) | 99.93 ± 0.13 | 8543.7 | 0.996 | 8160 |
| 1.15 | P2-Hybrid | 97.73 ± 0.53 | 7764.3 | 0.995 | 8373 |
| 1.3 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14223.2 | 0.996 | 4076 |
| 1.3 | B2: G-EDF+EDFNet | 97.53 ± 0.54 | 7970.7 | 0.992 | 3251 |
| 1.3 | B3: CPF+CPNet | 100.00 ± 0.00 | 16725.3 | 0.996 | 6287 |
| 1.3 | B5: Static-CAE | 100.00 ± 0.00 | 9020.9 | 0.996 | 6017 |
| 1.3 | P1-Core (a=0) | 100.00 ± 0.00 | 8871.6 | 0.996 | 8625 |
| 1.3 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 8871.6 | 0.996 | 8244 |
| 1.3 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 8871.6 | 0.996 | 8485 |
| 1.3 | P2-Hybrid | 97.67 ± 0.53 | 7972.6 | 0.994 | 8328 |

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

## C_Asymmetry (varying `branch_asymmetry`)

| branch_asymmetry | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 11863.7 | 0.995 | 3816 |
| 1.0 | B2: G-EDF+EDFNet | 98.67 ± 0.27 | 7111.8 | 0.995 | 3544 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 15147.4 | 0.996 | 6588 |
| 1.0 | B5: Static-CAE | 100.00 ± 0.00 | 7625.2 | 0.995 | 6524 |
| 1.0 | P1-Core (a=0) | 100.00 ± 0.00 | 7625.2 | 0.995 | 8705 |
| 1.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 7625.2 | 0.995 | 8225 |
| 1.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 7625.2 | 0.995 | 8163 |
| 1.0 | P2-Hybrid | 98.67 ± 0.27 | 7113.0 | 0.995 | 7720 |
| 3.0 | B1: G-EDF+FIFO | 99.87 ± 0.18 | 11314.6 | 0.995 | 4451 |
| 3.0 | B2: G-EDF+EDFNet | 97.47 ± 0.33 | 6482.6 | 0.993 | 4004 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 13911.0 | 0.996 | 8153 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 6988.6 | 0.995 | 7106 |
| 3.0 | P1-Core (a=0) | 99.80 ± 0.22 | 6922.3 | 0.995 | 10544 |
| 3.0 | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 6922.3 | 0.995 | 9187 |
| 3.0 | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 6922.3 | 0.995 | 9498 |
| 3.0 | P2-Hybrid | 97.40 ± 0.33 | 6483.8 | 0.994 | 10052 |
| 10.0 | B1: G-EDF+FIFO | 99.13 ± 0.33 | 16568.9 | 0.997 | 3023 |
| 10.0 | B2: G-EDF+EDFNet | 97.00 ± 0.71 | 9259.1 | 0.991 | 3164 |
| 10.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 21083.5 | 0.997 | 5460 |
| 10.0 | B5: Static-CAE | 99.93 ± 0.13 | 10219.8 | 0.997 | 6898 |
| 10.0 | P1-Core (a=0) | 99.60 ± 0.39 | 10047.3 | 0.997 | 7600 |
| 10.0 | P1-Backlog (a=0.5) | 99.60 ± 0.39 | 10047.3 | 0.997 | 7516 |
| 10.0 | P1-Backlog (a=1.0) | 99.60 ± 0.39 | 10047.3 | 0.997 | 7012 |
| 10.0 | P2-Hybrid | 96.93 ± 0.70 | 9260.4 | 0.993 | 6658 |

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

## D_Cores (varying `num_cores`)

| num_cores | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 97.67 ± 0.46 | 8017.8 | 0.995 | 4117 |
| 2 | B2: G-EDF+EDFNet | 96.07 ± 0.62 | 4626.4 | 0.993 | 3739 |
| 2 | B3: CPF+CPNet | 99.67 ± 0.27 | 13273.4 | 0.996 | 7605 |
| 2 | B5: Static-CAE | 97.80 ± 0.45 | 4852.6 | 0.995 | 7015 |
| 2 | P1-Core (a=0) | 97.53 ± 0.57 | 4805.4 | 0.995 | 9342 |
| 2 | P1-Backlog (a=0.5) | 97.60 ± 0.57 | 4805.4 | 0.995 | 9110 |
| 2 | P1-Backlog (a=1.0) | 97.60 ± 0.57 | 4805.5 | 0.995 | 9037 |
| 2 | P2-Hybrid | 96.07 ± 0.65 | 4626.2 | 0.994 | 9200 |
| 4 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 6312 |
| 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6134 |
| 4 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 0.996 | 13344 |
| 4 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 13035 |
| 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16571 |
| 4 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16327 |
| 4 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16654 |
| 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 16186 |
| 8 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14969.1 | 0.996 | 7168 |
| 8 | B2: G-EDF+EDFNet | 97.40 ± 0.43 | 8340.0 | 0.992 | 7445 |
| 8 | B3: CPF+CPNet | 100.00 ± 0.00 | 17114.8 | 0.996 | 14071 |
| 8 | B5: Static-CAE | 100.00 ± 0.00 | 9753.0 | 0.996 | 12464 |
| 8 | P1-Core (a=0) | 100.00 ± 0.00 | 9560.5 | 0.996 | 17813 |
| 8 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 9560.5 | 0.996 | 17750 |
| 8 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 9560.5 | 0.996 | 17116 |
| 8 | P2-Hybrid | 97.47 ± 0.43 | 8341.7 | 0.994 | 16944 |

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

## E_Topology (varying `correlated`)

| correlated | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 96.40 ± 1.17 | 3679.8 | 0.991 | 2686 |
| 0 | B2: G-EDF+EDFNet | 94.13 ± 1.40 | 2470.7 | 0.987 | 2669 |
| 0 | B3: CPF+CPNet | 98.87 ± 0.62 | 5030.1 | 0.992 | 6768 |
| 0 | B5: Static-CAE | 97.87 ± 1.02 | 2788.8 | 0.990 | 5589 |
| 0 | P1-Core (a=0) | 97.87 ± 1.02 | 2788.8 | 0.990 | 9751 |
| 0 | P1-Backlog (a=0.5) | 97.87 ± 1.02 | 2788.8 | 0.990 | 9025 |
| 0 | P1-Backlog (a=1.0) | 97.87 ± 1.02 | 2788.8 | 0.990 | 9120 |
| 0 | P2-Hybrid | 94.73 ± 1.33 | 2472.2 | 0.988 | 8909 |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 6499 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6285 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 0.996 | 11416 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 11274 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16024 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16868 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16002 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 15554 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `correlated=0`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `correlated=1`: -0.20 pp ± 0.22 pp (wins=3, ties=22, losses=0, p=0.08326)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `correlated=0`: +0.60 pp ± 0.59 pp (wins=2, ties=16, losses=7, p=0.09573)
- `correlated=1`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `correlated=0`: -3.13 pp ± 0.83 pp (wins=23, ties=2, losses=0, p=2.422e-05)
- `correlated=1`: -2.47 pp ± 0.50 pp (wins=23, ties=2, losses=0, p=2.148e-05)

## F_ModerateCCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.25 | B1: G-EDF+FIFO | 0.00 ± 0.00 | 0.0 | 0.596 | 5267 |
| 0.25 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 0.0 | 0.595 | 5048 |
| 0.25 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.596 | 10154 |
| 0.25 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.596 | 9718 |
| 0.25 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.596 | 14667 |
| 0.25 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.596 | 14422 |
| 0.25 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.596 | 14731 |
| 0.25 | P2-Hybrid | 0.00 ± 0.00 | 0.0 | 0.596 | 14020 |
| 0.4 | B1: G-EDF+FIFO | 29.60 ± 8.95 | 40.2 | 0.924 | 4842 |
| 0.4 | B2: G-EDF+EDFNet | 12.00 ± 6.45 | 11.1 | 0.919 | 4817 |
| 0.4 | B3: CPF+CPNet | 41.00 ± 7.01 | 402.1 | 0.932 | 9424 |
| 0.4 | B5: Static-CAE | 11.13 ± 6.99 | 9.7 | 0.928 | 9080 |
| 0.4 | P1-Core (a=0) | 10.33 ± 6.95 | 9.0 | 0.927 | 13663 |
| 0.4 | P1-Backlog (a=0.5) | 10.33 ± 6.95 | 9.0 | 0.927 | 13170 |
| 0.4 | P1-Backlog (a=1.0) | 10.33 ± 6.95 | 9.0 | 0.927 | 13487 |
| 0.4 | P2-Hybrid | 11.53 ± 6.29 | 10.9 | 0.920 | 13904 |
| 0.55 | B1: G-EDF+FIFO | 91.73 ± 1.57 | 1331.8 | 0.982 | 6897 |
| 0.55 | B2: G-EDF+EDFNet | 84.67 ± 2.65 | 698.5 | 0.969 | 6630 |
| 0.55 | B3: CPF+CPNet | 97.60 ± 0.87 | 3586.5 | 0.983 | 12120 |
| 0.55 | B5: Static-CAE | 88.47 ± 2.33 | 747.6 | 0.979 | 11048 |
| 0.55 | P1-Core (a=0) | 87.60 ± 2.61 | 733.4 | 0.979 | 15788 |
| 0.55 | P1-Backlog (a=0.5) | 87.60 ± 2.61 | 733.4 | 0.979 | 15497 |
| 0.55 | P1-Backlog (a=1.0) | 87.60 ± 2.61 | 733.5 | 0.979 | 15576 |
| 0.55 | P2-Hybrid | 84.60 ± 2.60 | 698.4 | 0.970 | 15303 |
| 0.7 | B1: G-EDF+FIFO | 95.80 ± 0.82 | 2964.6 | 0.988 | 6294 |
| 0.7 | B2: G-EDF+EDFNet | 90.73 ± 1.32 | 1638.3 | 0.979 | 5083 |
| 0.7 | B3: CPF+CPNet | 99.13 ± 0.43 | 5530.8 | 0.989 | 11112 |
| 0.7 | B5: Static-CAE | 94.13 ± 1.21 | 1743.4 | 0.987 | 9839 |
| 0.7 | P1-Core (a=0) | 93.00 ± 1.36 | 1719.5 | 0.987 | 13529 |
| 0.7 | P1-Backlog (a=0.5) | 93.00 ± 1.36 | 1719.5 | 0.987 | 13871 |
| 0.7 | P1-Backlog (a=1.0) | 93.00 ± 1.36 | 1719.5 | 0.987 | 13083 |
| 0.7 | P2-Hybrid | 90.80 ± 1.34 | 1638.0 | 0.980 | 14450 |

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

## G_Locality (varying `comm_mode`)

| comm_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| AlwaysNetwork | B1: G-EDF+FIFO | 99.53 ± 0.30 | 12584.5 | 0.996 | 4890 |
| AlwaysNetwork | B2: G-EDF+EDFNet | 97.60 ± 0.57 | 7121.7 | 0.992 | 4556 |
| AlwaysNetwork | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.3 | 0.996 | 8360 |
| AlwaysNetwork | B5: Static-CAE | 99.93 ± 0.13 | 7761.9 | 0.996 | 7484 |
| AlwaysNetwork | P1-Core (a=0) | 99.80 ± 0.22 | 7662.1 | 0.996 | 11457 |
| AlwaysNetwork | P1-Backlog (a=0.5) | 99.80 ± 0.22 | 7662.3 | 0.996 | 11076 |
| AlwaysNetwork | P1-Backlog (a=1.0) | 99.80 ± 0.22 | 7662.8 | 0.996 | 10421 |
| AlwaysNetwork | P2-Hybrid | 97.60 ± 0.57 | 7123.2 | 0.994 | 11089 |
| LocalityAware | B1: G-EDF+FIFO | 79.40 ± 1.25 | 604.2 | 0.982 | 3552 |
| LocalityAware | B2: G-EDF+EDFNet | 68.00 ± 1.47 | 326.0 | 0.979 | 3734 |
| LocalityAware | B3: CPF+CPNet | 66.20 ± 1.80 | 1414.5 | 0.984 | 7671 |
| LocalityAware | B5: Static-CAE | 69.40 ± 1.48 | 339.9 | 0.980 | 6577 |
| LocalityAware | P1-Core (a=0) | 69.40 ± 1.48 | 339.9 | 0.980 | 10079 |
| LocalityAware | P1-Backlog (a=0.5) | 69.47 ± 1.47 | 340.2 | 0.980 | 9757 |
| LocalityAware | P1-Backlog (a=1.0) | 69.93 ± 1.65 | 340.9 | 0.980 | 10041 |
| LocalityAware | P2-Hybrid | 68.07 ± 1.46 | 326.2 | 0.980 | 9938 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: -0.13 pp ± 0.18 pp (wins=2, ties=23, losses=0, p=0.1573)
- `comm_mode=LocalityAware`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: +0.00 pp ± 0.00 pp (wins=0, ties=25, losses=0, p=1)
- `comm_mode=LocalityAware`: +0.07 pp ± 0.23 pp (wins=1, ties=22, losses=2, p=0.4142)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `comm_mode=AlwaysNetwork`: -2.20 pp ± 0.56 pp (wins=21, ties=4, losses=0, p=4.435e-05)
- `comm_mode=LocalityAware`: -1.33 pp ± 0.82 pp (wins=15, ties=6, losses=4, p=0.00743)

## H_Channels (varying `num_channels`)

| num_channels | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | B1: G-EDF+FIFO | 99.40 ± 0.32 | 12587.2 | 0.996 | 4239 |
| 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 3949 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15849.1 | 0.996 | 6606 |
| 1 | B5: Static-CAE | 99.93 ± 0.13 | 7755.9 | 0.996 | 6355 |
| 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 8574 |
| 1 | P1-Backlog (a=0.5) | 99.73 ± 0.24 | 7655.9 | 0.996 | 8793 |
| 1 | P1-Backlog (a=1.0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 8238 |
| 1 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 8365 |
| 2 | B1: G-EDF+FIFO | 97.07 ± 0.74 | 3780.3 | 0.986 | 3505 |
| 2 | B2: G-EDF+EDFNet | 92.20 ± 0.82 | 2119.6 | 0.970 | 3267 |
| 2 | B3: CPF+CPNet | 99.60 ± 0.34 | 6338.1 | 0.989 | 6186 |
| 2 | B5: Static-CAE | 96.67 ± 0.94 | 2321.4 | 0.986 | 5627 |
| 2 | P1-Core (a=0) | 95.80 ± 1.00 | 2274.1 | 0.986 | 8083 |
| 2 | P1-Backlog (a=0.5) | 95.80 ± 1.00 | 2274.1 | 0.986 | 7754 |
| 2 | P1-Backlog (a=1.0) | 95.80 ± 1.00 | 2274.1 | 0.986 | 7861 |
| 2 | P2-Hybrid | 91.93 ± 0.94 | 2120.1 | 0.979 | 8074 |
| 4 | B1: G-EDF+FIFO | 22.33 ± 7.61 | 28.3 | 0.886 | 2535 |
| 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 2706 |
| 4 | B3: CPF+CPNet | 29.33 ± 8.00 | 280.8 | 0.896 | 4563 |
| 4 | B5: Static-CAE | 5.80 ± 5.45 | 5.0 | 0.892 | 4517 |
| 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 6849 |
| 4 | P1-Backlog (a=0.5) | 5.07 ± 5.28 | 4.1 | 0.893 | 6805 |
| 4 | P1-Backlog (a=1.0) | 5.27 ± 5.26 | 4.3 | 0.893 | 6980 |
| 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 7150 |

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

## I_Preemption (varying `exec_mode`)

| exec_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| NonPreemptive | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 4299 |
| NonPreemptive | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 5048 |
| NonPreemptive | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 0.959 | 9100 |
| NonPreemptive | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 9233 |
| NonPreemptive | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 11907 |
| NonPreemptive | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 0.953 | 11819 |
| NonPreemptive | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 0.953 | 12656 |
| NonPreemptive | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 12597 |
| Preemptive | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 0.949 | 5159 |
| Preemptive | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 0.940 | 5677 |
| Preemptive | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 0.959 | 10841 |
| Preemptive | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 0.952 | 10957 |
| Preemptive | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 0.952 | 15680 |
| Preemptive | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 0.952 | 15391 |
| Preemptive | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 0.952 | 15613 |
| Preemptive | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 0.941 | 15512 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: -0.87 pp ± 0.76 pp (wins=12, ties=8, losses=5, p=0.03502)
- `exec_mode=Preemptive`: -1.27 pp ± 0.76 pp (wins=14, ties=9, losses=2, p=0.005438)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: -0.40 pp ± 0.85 pp (wins=8, ties=12, losses=5, p=0.4001)
- `exec_mode=Preemptive`: -0.13 pp ± 1.21 pp (wins=8, ties=10, losses=7, p=0.887)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `exec_mode=NonPreemptive`: -1.93 pp ± 1.96 pp (wins=13, ties=4, losses=8, p=0.1301)
- `exec_mode=Preemptive`: -1.67 pp ± 1.98 pp (wins=13, ties=2, losses=10, p=0.2012)

## J_CtxSwitch (varying `ctx_switch_us`)

| ctx_switch_us | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 59.07 ± 9.61 | 161.0 | 0.949 | 5170 |
| 0 | B2: G-EDF+EDFNet | 40.80 ± 10.13 | 67.4 | 0.940 | 5059 |
| 0 | B3: CPF+CPNet | 64.20 ± 6.53 | 887.7 | 0.959 | 10651 |
| 0 | B5: Static-CAE | 43.60 ± 11.41 | 68.2 | 0.952 | 11427 |
| 0 | P1-Core (a=0) | 42.33 ± 11.52 | 65.5 | 0.952 | 15708 |
| 0 | P1-Backlog (a=0.5) | 42.40 ± 11.50 | 65.5 | 0.952 | 15830 |
| 0 | P1-Backlog (a=1.0) | 42.40 ± 11.50 | 65.5 | 0.952 | 17143 |
| 0 | P2-Hybrid | 40.67 ± 10.46 | 66.7 | 0.941 | 15996 |
| 5 | B1: G-EDF+FIFO | 59.27 ± 9.64 | 161.7 | 0.949 | 5727 |
| 5 | B2: G-EDF+EDFNet | 41.07 ± 10.23 | 67.8 | 0.940 | 5577 |
| 5 | B3: CPF+CPNet | 63.87 ± 6.63 | 884.4 | 0.959 | 11564 |
| 5 | B5: Static-CAE | 43.87 ± 11.42 | 68.6 | 0.952 | 11159 |
| 5 | P1-Core (a=0) | 42.67 ± 11.57 | 66.0 | 0.952 | 16309 |
| 5 | P1-Backlog (a=0.5) | 42.73 ± 11.55 | 66.0 | 0.952 | 16564 |
| 5 | P1-Backlog (a=1.0) | 42.73 ± 11.55 | 66.1 | 0.952 | 16799 |
| 5 | P2-Hybrid | 40.80 ± 10.52 | 67.2 | 0.941 | 15680 |
| 15 | B1: G-EDF+FIFO | 59.33 ± 9.81 | 162.1 | 0.949 | 6317 |
| 15 | B2: G-EDF+EDFNet | 42.73 ± 10.15 | 70.3 | 0.940 | 6564 |
| 15 | B3: CPF+CPNet | 64.53 ± 6.73 | 884.7 | 0.959 | 10884 |
| 15 | B5: Static-CAE | 44.47 ± 11.40 | 69.8 | 0.951 | 12189 |
| 15 | P1-Core (a=0) | 43.20 ± 11.49 | 67.7 | 0.952 | 16964 |
| 15 | P1-Backlog (a=0.5) | 43.27 ± 11.53 | 67.7 | 0.952 | 17540 |
| 15 | P1-Backlog (a=1.0) | 43.33 ± 11.53 | 67.8 | 0.952 | 21595 |
| 15 | P2-Hybrid | 42.00 ± 10.62 | 69.0 | 0.941 | 15116 |
| 30 | B1: G-EDF+FIFO | 62.20 ± 8.99 | 170.4 | 0.947 | 6057 |
| 30 | B2: G-EDF+EDFNet | 46.47 ± 9.83 | 76.8 | 0.938 | 5574 |
| 30 | B3: CPF+CPNet | 64.80 ± 6.96 | 878.8 | 0.958 | 14114 |
| 30 | B5: Static-CAE | 47.00 ± 11.28 | 74.9 | 0.951 | 11626 |
| 30 | P1-Core (a=0) | 45.20 ± 11.45 | 71.6 | 0.951 | 16378 |
| 30 | P1-Backlog (a=0.5) | 45.27 ± 11.47 | 71.7 | 0.951 | 17044 |
| 30 | P1-Backlog (a=1.0) | 45.73 ± 11.40 | 73.4 | 0.951 | 16150 |
| 30 | P2-Hybrid | 46.13 ± 9.97 | 76.3 | 0.938 | 16594 |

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

## K_EarlyExec (varying `actual_min_ratio`)

| actual_min_ratio | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.5 | B1: G-EDF+FIFO | 51.73 ± 10.58 | 135.5 | 0.958 | 4989 |
| 0.5 | B2: G-EDF+EDFNet | 33.33 ± 10.08 | 49.0 | 0.948 | 4950 |
| 0.5 | B3: CPF+CPNet | 63.33 ± 6.35 | 877.7 | 0.964 | 10408 |
| 0.5 | B5: Static-CAE | 38.53 ± 11.50 | 56.2 | 0.958 | 9577 |
| 0.5 | P1-Core (a=0) | 37.00 ± 11.29 | 52.9 | 0.959 | 14336 |
| 0.5 | P1-Backlog (a=0.5) | 37.00 ± 11.29 | 52.9 | 0.959 | 13415 |
| 0.5 | P1-Backlog (a=1.0) | 37.00 ± 11.29 | 52.9 | 0.959 | 14809 |
| 0.5 | P2-Hybrid | 33.27 ± 10.10 | 49.2 | 0.949 | 14719 |
| 0.7 | B1: G-EDF+FIFO | 55.27 ± 10.25 | 145.7 | 0.955 | 6375 |
| 0.7 | B2: G-EDF+EDFNet | 38.00 ± 10.28 | 57.2 | 0.945 | 5191 |
| 0.7 | B3: CPF+CPNet | 63.73 ± 6.18 | 899.3 | 0.962 | 10795 |
| 0.7 | B5: Static-CAE | 40.87 ± 11.49 | 61.2 | 0.956 | 10767 |
| 0.7 | P1-Core (a=0) | 39.33 ± 11.39 | 57.9 | 0.956 | 16082 |
| 0.7 | P1-Backlog (a=0.5) | 39.33 ± 11.39 | 57.8 | 0.956 | 15994 |
| 0.7 | P1-Backlog (a=1.0) | 39.33 ± 11.39 | 57.8 | 0.956 | 15227 |
| 0.7 | P2-Hybrid | 36.80 ± 10.30 | 56.2 | 0.947 | 16470 |
| 1.0 | B1: G-EDF+FIFO | 58.60 ± 10.16 | 160.2 | 0.950 | 5352 |
| 1.0 | B2: G-EDF+EDFNet | 41.40 ± 10.22 | 67.3 | 0.940 | 5983 |
| 1.0 | B3: CPF+CPNet | 64.13 ± 6.47 | 886.7 | 0.959 | 10481 |
| 1.0 | B5: Static-CAE | 43.80 ± 11.40 | 68.8 | 0.952 | 10847 |
| 1.0 | P1-Core (a=0) | 42.93 ± 11.59 | 66.1 | 0.953 | 17381 |
| 1.0 | P1-Backlog (a=0.5) | 43.00 ± 11.63 | 66.1 | 0.953 | 15299 |
| 1.0 | P1-Backlog (a=1.0) | 43.00 ± 11.63 | 66.1 | 0.953 | 15987 |
| 1.0 | P2-Hybrid | 41.00 ± 10.39 | 66.9 | 0.941 | 17440 |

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

## L_RandomCDAG (varying `rand_branches`)

| rand_branches | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 0.898 | 8043 |
| 2 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 0.898 | 8022 |
| 2 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 0.903 | 20784 |
| 2 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 0.902 | 22892 |
| 2 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 0.902 | 58243 |
| 2 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 0.902 | 35627 |
| 2 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 0.902 | 34909 |
| 2 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 0.898 | 39255 |
| 3 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 0.898 | 9129 |
| 3 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 0.898 | 8562 |
| 3 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 0.903 | 21574 |
| 3 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 0.902 | 22043 |
| 3 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 0.902 | 49329 |
| 3 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 0.902 | 39831 |
| 3 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 0.902 | 39915 |
| 3 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 0.898 | 41502 |
| 4 | B1: G-EDF+FIFO | 37.80 ± 7.27 | 72.3 | 0.898 | 7989 |
| 4 | B2: G-EDF+EDFNet | 17.33 ± 7.20 | 16.1 | 0.898 | 8132 |
| 4 | B3: CPF+CPNet | 35.80 ± 6.69 | 240.7 | 0.903 | 19788 |
| 4 | B5: Static-CAE | 12.13 ± 7.20 | 11.2 | 0.902 | 20590 |
| 4 | P1-Core (a=0) | 11.20 ± 6.95 | 10.1 | 0.902 | 36940 |
| 4 | P1-Backlog (a=0.5) | 11.13 ± 6.94 | 10.1 | 0.902 | 36013 |
| 4 | P1-Backlog (a=1.0) | 11.13 ± 6.94 | 10.1 | 0.902 | 36071 |
| 4 | P2-Hybrid | 16.80 ± 7.30 | 16.3 | 0.898 | 36822 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = first better):**
- `rand_branches=2`: -0.93 pp ± 0.66 pp (wins=9, ties=15, losses=1, p=0.02437)
- `rand_branches=3`: -0.93 pp ± 0.66 pp (wins=9, ties=15, losses=1, p=0.02437)
- `rand_branches=4`: -0.93 pp ± 0.66 pp (wins=9, ties=15, losses=1, p=0.02437)

**Paired `P2-Hybrid - B2_GEDF_EDFNet` ΔDMR (negative = first better):**
- `rand_branches=2`: -0.53 pp ± 0.92 pp (wins=10, ties=8, losses=7, p=0.4451)
- `rand_branches=3`: -0.53 pp ± 0.92 pp (wins=10, ties=8, losses=7, p=0.4451)
- `rand_branches=4`: -0.53 pp ± 0.92 pp (wins=10, ties=8, losses=7, p=0.4451)

**Paired `P2-Hybrid - P1-Core` ΔDMR (negative = first better):**
- `rand_branches=2`: +5.60 pp ± 1.82 pp (wins=0, ties=3, losses=22, p=3.926e-05)
- `rand_branches=3`: +5.60 pp ± 1.82 pp (wins=0, ties=3, losses=22, p=3.926e-05)
- `rand_branches=4`: +5.60 pp ± 1.82 pp (wins=0, ties=3, losses=22, p=3.926e-05)

## M_HybridThreshold (varying `num_channels`, `hybrid_threshold`)

| q | k/ch | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | 1 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6735 |
| 1 | 1 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16217 |
| 1 | 1 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 16779 |
| 1 | 2 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6750 |
| 1 | 2 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 15909 |
| 1 | 2 | P2-Hybrid | 97.27 ± 0.53 | 7119.2 | 0.992 | 15482 |
| 1 | 4 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6512 |
| 1 | 4 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 15273 |
| 1 | 4 | P2-Hybrid | 97.27 ± 0.53 | 7120.7 | 0.994 | 15601 |
| 1 | 8 | B2: G-EDF+EDFNet | 97.27 ± 0.53 | 7119.2 | 0.992 | 6712 |
| 1 | 8 | P1-Core (a=0) | 99.73 ± 0.24 | 7655.9 | 0.996 | 16034 |
| 1 | 8 | P2-Hybrid | 97.47 ± 0.54 | 7125.6 | 0.996 | 15796 |
| 4 | 1 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5154 |
| 4 | 1 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 14651 |
| 4 | 1 | P2-Hybrid | 11.27 ± 4.39 | 10.9 | 0.882 | 14465 |
| 4 | 2 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5031 |
| 4 | 2 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 13716 |
| 4 | 2 | P2-Hybrid | 7.53 ± 4.18 | 8.2 | 0.888 | 13716 |
| 4 | 4 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 5084 |
| 4 | 4 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 14228 |
| 4 | 4 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 14555 |
| 4 | 8 | B2: G-EDF+EDFNet | 12.80 ± 4.98 | 11.7 | 0.881 | 4986 |
| 4 | 8 | P1-Core (a=0) | 5.13 ± 5.27 | 4.1 | 0.893 | 13830 |
| 4 | 8 | P2-Hybrid | 5.13 ± 5.27 | 4.1 | 0.893 | 14165 |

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
