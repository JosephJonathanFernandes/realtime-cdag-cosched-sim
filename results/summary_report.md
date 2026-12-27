# Milestone 6 Empirical Experiment Summary

> **Methodological Note:** All results below are empirical simulation measurements across
> synthetic paired-seed workloads (not formal schedulability guarantees). `max_obs_tardiness_us`
> is the maximum observed tardiness, not a proven worst-case bound.

## A_CCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.1 | B1: G-EDF+FIFO | 0.06 ± 0.11 | 0.0 | 0.253 | 2736 |
| 0.1 | B2: G-EDF+EDFNet | 0.06 ± 0.11 | 0.0 | 0.253 | 2772 |
| 0.1 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.253 | 5040 |
| 0.1 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.253 | 5388 |
| 0.1 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.253 | 7582 |
| 0.1 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.253 | 7579 |
| 0.1 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.253 | 7345 |
| 1.0 | B1: G-EDF+FIFO | 98.50 ± 0.39 | 6771.7 | 0.993 | 5289 |
| 1.0 | B2: G-EDF+EDFNet | 96.22 ± 0.63 | 3858.1 | 0.988 | 4527 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 9596.7 | 0.994 | 11251 |
| 1.0 | B5: Static-CAE | 99.00 ± 0.40 | 4133.7 | 0.993 | 8514 |
| 1.0 | P1-Core (a=0) | 98.67 ± 0.53 | 4083.1 | 0.993 | 12270 |
| 1.0 | P1-Backlog (a=0.5) | 98.67 ± 0.53 | 4083.1 | 0.993 | 11415 |
| 1.0 | P1-Backlog (a=1.0) | 98.67 ± 0.53 | 4083.1 | 0.993 | 12298 |
| 3.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 30091.6 | 0.998 | 5942 |
| 3.0 | B2: G-EDF+EDFNet | 98.06 ± 0.32 | 16850.1 | 0.997 | 5374 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 34412.2 | 0.998 | 12373 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 19209.5 | 0.998 | 10675 |
| 3.0 | P1-Core (a=0) | 99.94 ± 0.11 | 18876.9 | 0.998 | 13692 |
| 3.0 | P1-Backlog (a=0.5) | 99.94 ± 0.11 | 18876.9 | 0.998 | 14704 |
| 3.0 | P1-Backlog (a=1.0) | 99.94 ± 0.11 | 18876.9 | 0.998 | 14616 |
| 5.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 53619.9 | 0.999 | 4633 |
| 5.0 | B2: G-EDF+EDFNet | 98.22 ± 0.38 | 29698.9 | 0.999 | 3799 |
| 5.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 59191.2 | 0.999 | 9124 |
| 5.0 | B5: Static-CAE | 100.00 ± 0.00 | 35897.5 | 0.999 | 8255 |
| 5.0 | P1-Core (a=0) | 100.00 ± 0.00 | 35064.9 | 0.999 | 9945 |
| 5.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 35064.9 | 0.999 | 10753 |
| 5.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 35064.9 | 0.999 | 10311 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `target_ccr=0.1`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)
- `target_ccr=1.0`: -0.33 pp ± 0.29 pp (wins=5, ties=25, losses=0)
- `target_ccr=3.0`: -0.06 pp ± 0.11 pp (wins=1, ties=29, losses=0)
- `target_ccr=5.0`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)

## B_Utilization (varying `target_u`)

| target_u | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.4 | B1: G-EDF+FIFO | 97.50 ± 0.54 | 7436.0 | 0.995 | 3693 |
| 0.4 | B2: G-EDF+EDFNet | 95.61 ± 0.84 | 4303.1 | 0.993 | 3275 |
| 0.4 | B3: CPF+CPNet | 99.28 ± 0.34 | 12856.5 | 0.996 | 7332 |
| 0.4 | B5: Static-CAE | 97.33 ± 0.78 | 4503.9 | 0.995 | 6431 |
| 0.4 | P1-Core (a=0) | 97.11 ± 0.84 | 4460.1 | 0.995 | 8762 |
| 0.4 | P1-Backlog (a=0.5) | 97.11 ± 0.84 | 4460.1 | 0.995 | 8325 |
| 0.4 | P1-Backlog (a=1.0) | 97.11 ± 0.84 | 4460.1 | 0.995 | 8522 |
| 0.7 | B1: G-EDF+FIFO | 99.22 ± 0.34 | 11569.1 | 0.996 | 4493 |
| 0.7 | B2: G-EDF+EDFNet | 96.67 ± 0.44 | 6575.6 | 0.993 | 4079 |
| 0.7 | B3: CPF+CPNet | 100.00 ± 0.00 | 15276.6 | 0.996 | 9559 |
| 0.7 | B5: Static-CAE | 99.67 ± 0.29 | 7068.2 | 0.996 | 8043 |
| 0.7 | P1-Core (a=0) | 99.44 ± 0.36 | 6984.9 | 0.996 | 10496 |
| 0.7 | P1-Backlog (a=0.5) | 99.44 ± 0.36 | 6984.9 | 0.996 | 10840 |
| 0.7 | P1-Backlog (a=1.0) | 99.44 ± 0.36 | 6984.9 | 0.996 | 10720 |
| 0.95 | B1: G-EDF+FIFO | 99.94 ± 0.11 | 13062.4 | 0.996 | 5089 |
| 0.95 | B2: G-EDF+EDFNet | 97.50 ± 0.44 | 7372.9 | 0.992 | 4609 |
| 0.95 | B3: CPF+CPNet | 100.00 ± 0.00 | 16086.2 | 0.996 | 10718 |
| 0.95 | B5: Static-CAE | 99.94 ± 0.11 | 8101.8 | 0.996 | 8824 |
| 0.95 | P1-Core (a=0) | 99.78 ± 0.26 | 7987.9 | 0.996 | 11444 |
| 0.95 | P1-Backlog (a=0.5) | 99.78 ± 0.26 | 7987.9 | 0.996 | 11553 |
| 0.95 | P1-Backlog (a=1.0) | 99.78 ± 0.26 | 7987.9 | 0.996 | 11315 |
| 1.15 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 13800.4 | 0.996 | 4051 |
| 1.15 | B2: G-EDF+EDFNet | 97.61 ± 0.46 | 7754.9 | 0.993 | 3634 |
| 1.15 | B3: CPF+CPNet | 100.00 ± 0.00 | 16480.7 | 0.996 | 8401 |
| 1.15 | B5: Static-CAE | 100.00 ± 0.00 | 8667.0 | 0.996 | 7363 |
| 1.15 | P1-Core (a=0) | 99.89 ± 0.15 | 8532.4 | 0.996 | 8603 |
| 1.15 | P1-Backlog (a=0.5) | 99.89 ± 0.15 | 8532.4 | 0.996 | 8763 |
| 1.15 | P1-Backlog (a=1.0) | 99.89 ± 0.15 | 8532.4 | 0.996 | 9166 |
| 1.3 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14210.6 | 0.996 | 4288 |
| 1.3 | B2: G-EDF+EDFNet | 97.50 ± 0.46 | 7962.5 | 0.993 | 3859 |
| 1.3 | B3: CPF+CPNet | 100.00 ± 0.00 | 16696.8 | 0.996 | 8774 |
| 1.3 | B5: Static-CAE | 100.00 ± 0.00 | 9012.3 | 0.996 | 7627 |
| 1.3 | P1-Core (a=0) | 99.94 ± 0.11 | 8863.0 | 0.996 | 9781 |
| 1.3 | P1-Backlog (a=0.5) | 99.94 ± 0.11 | 8863.0 | 0.996 | 9479 |
| 1.3 | P1-Backlog (a=1.0) | 99.94 ± 0.11 | 8863.0 | 0.996 | 9946 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `target_u=0.4`: -0.22 pp ± 0.26 pp (wins=3, ties=27, losses=0)
- `target_u=0.7`: -0.22 pp ± 0.21 pp (wins=4, ties=26, losses=0)
- `target_u=0.95`: -0.17 pp ± 0.24 pp (wins=2, ties=28, losses=0)
- `target_u=1.15`: -0.11 pp ± 0.15 pp (wins=2, ties=28, losses=0)
- `target_u=1.3`: -0.06 pp ± 0.11 pp (wins=1, ties=29, losses=0)

## C_Asymmetry (varying `branch_asymmetry`)

| branch_asymmetry | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1.0 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 11866.2 | 0.995 | 4283 |
| 1.0 | B2: G-EDF+EDFNet | 98.61 ± 0.23 | 7113.7 | 0.995 | 4086 |
| 1.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 15163.4 | 0.996 | 8981 |
| 1.0 | B5: Static-CAE | 100.00 ± 0.00 | 7627.1 | 0.995 | 7798 |
| 1.0 | P1-Core (a=0) | 100.00 ± 0.00 | 7627.1 | 0.995 | 10033 |
| 1.0 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 7627.1 | 0.995 | 10278 |
| 1.0 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 7627.1 | 0.995 | 10309 |
| 3.0 | B1: G-EDF+FIFO | 99.89 ± 0.15 | 11301.5 | 0.995 | 4246 |
| 3.0 | B2: G-EDF+EDFNet | 97.50 ± 0.30 | 6477.1 | 0.994 | 3851 |
| 3.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 13886.0 | 0.996 | 9133 |
| 3.0 | B5: Static-CAE | 100.00 ± 0.00 | 6981.3 | 0.995 | 7721 |
| 3.0 | P1-Core (a=0) | 99.78 ± 0.21 | 6914.5 | 0.995 | 10004 |
| 3.0 | P1-Backlog (a=0.5) | 99.78 ± 0.21 | 6914.5 | 0.995 | 10534 |
| 3.0 | P1-Backlog (a=1.0) | 99.78 ± 0.21 | 6914.5 | 0.995 | 10083 |
| 10.0 | B1: G-EDF+FIFO | 99.28 ± 0.30 | 16544.1 | 0.997 | 4098 |
| 10.0 | B2: G-EDF+EDFNet | 96.94 ± 0.63 | 9249.5 | 0.992 | 3743 |
| 10.0 | B3: CPF+CPNet | 100.00 ± 0.00 | 21037.9 | 0.997 | 8445 |
| 10.0 | B5: Static-CAE | 99.89 ± 0.15 | 10206.1 | 0.997 | 7398 |
| 10.0 | P1-Core (a=0) | 99.50 ± 0.39 | 10032.5 | 0.997 | 9461 |
| 10.0 | P1-Backlog (a=0.5) | 99.50 ± 0.39 | 10032.5 | 0.997 | 10105 |
| 10.0 | P1-Backlog (a=1.0) | 99.50 ± 0.39 | 10032.5 | 0.997 | 9604 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `branch_asymmetry=1.0`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)
- `branch_asymmetry=3.0`: -0.22 pp ± 0.21 pp (wins=4, ties=26, losses=0)
- `branch_asymmetry=10.0`: -0.39 pp ± 0.34 pp (wins=5, ties=25, losses=0)

## D_Cores (varying `num_cores`)

| num_cores | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 2 | B1: G-EDF+FIFO | 97.78 ± 0.42 | 7989.7 | 0.995 | 4628 |
| 2 | B2: G-EDF+EDFNet | 95.83 ± 0.83 | 4615.3 | 0.993 | 4449 |
| 2 | B3: CPF+CPNet | 99.67 ± 0.24 | 13240.5 | 0.996 | 9890 |
| 2 | B5: Static-CAE | 97.72 ± 0.60 | 4841.3 | 0.995 | 8550 |
| 2 | P1-Core (a=0) | 97.39 ± 0.71 | 4794.0 | 0.995 | 11235 |
| 2 | P1-Backlog (a=0.5) | 97.44 ± 0.71 | 4794.0 | 0.995 | 11197 |
| 2 | P1-Backlog (a=1.0) | 97.44 ± 0.71 | 4794.1 | 0.995 | 11629 |
| 4 | B1: G-EDF+FIFO | 99.50 ± 0.28 | 12568.1 | 0.996 | 5954 |
| 4 | B2: G-EDF+EDFNet | 97.28 ± 0.48 | 7110.6 | 0.993 | 8429 |
| 4 | B3: CPF+CPNet | 100.00 ± 0.00 | 15819.5 | 0.996 | 13142 |
| 4 | B5: Static-CAE | 99.94 ± 0.11 | 7746.0 | 0.996 | 11095 |
| 4 | P1-Core (a=0) | 99.67 ± 0.29 | 7645.4 | 0.996 | 14077 |
| 4 | P1-Backlog (a=0.5) | 99.67 ± 0.29 | 7645.4 | 0.996 | 13379 |
| 4 | P1-Backlog (a=1.0) | 99.67 ± 0.29 | 7645.4 | 0.996 | 13922 |
| 8 | B1: G-EDF+FIFO | 100.00 ± 0.00 | 14956.6 | 0.996 | 6081 |
| 8 | B2: G-EDF+EDFNet | 97.50 ± 0.41 | 8331.1 | 0.992 | 5500 |
| 8 | B3: CPF+CPNet | 100.00 ± 0.00 | 17086.7 | 0.996 | 13046 |
| 8 | B5: Static-CAE | 100.00 ± 0.00 | 9742.2 | 0.996 | 11668 |
| 8 | P1-Core (a=0) | 100.00 ± 0.00 | 9550.4 | 0.996 | 14787 |
| 8 | P1-Backlog (a=0.5) | 100.00 ± 0.00 | 9550.4 | 0.996 | 14599 |
| 8 | P1-Backlog (a=1.0) | 100.00 ± 0.00 | 9550.4 | 0.996 | 15187 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `num_cores=2`: -0.33 pp ± 0.24 pp (wins=6, ties=24, losses=0)
- `num_cores=4`: -0.28 pp ± 0.28 pp (wins=4, ties=26, losses=0)
- `num_cores=8`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)

## E_Topology (varying `correlated`)

| correlated | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | B1: G-EDF+FIFO | 96.61 ± 1.04 | 3773.5 | 0.992 | 2447 |
| 0 | B2: G-EDF+EDFNet | 94.28 ± 1.18 | 2529.2 | 0.987 | 2123 |
| 0 | B3: CPF+CPNet | 98.94 ± 0.55 | 5141.5 | 0.993 | 5735 |
| 0 | B5: Static-CAE | 98.06 ± 0.91 | 2856.5 | 0.990 | 5407 |
| 0 | P1-Core (a=0) | 98.06 ± 0.91 | 2856.5 | 0.990 | 8481 |
| 0 | P1-Backlog (a=0.5) | 98.06 ± 0.91 | 2856.5 | 0.990 | 8714 |
| 0 | P1-Backlog (a=1.0) | 98.06 ± 0.91 | 2856.5 | 0.990 | 8153 |
| 1 | B1: G-EDF+FIFO | 99.50 ± 0.28 | 12568.1 | 0.996 | 4627 |
| 1 | B2: G-EDF+EDFNet | 97.28 ± 0.48 | 7110.6 | 0.993 | 3942 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15819.5 | 0.996 | 9466 |
| 1 | B5: Static-CAE | 99.94 ± 0.11 | 7746.0 | 0.996 | 8068 |
| 1 | P1-Core (a=0) | 99.67 ± 0.29 | 7645.4 | 0.996 | 10444 |
| 1 | P1-Backlog (a=0.5) | 99.67 ± 0.29 | 7645.4 | 0.996 | 10236 |
| 1 | P1-Backlog (a=1.0) | 99.67 ± 0.29 | 7645.4 | 0.996 | 10200 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `correlated=0`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)
- `correlated=1`: -0.28 pp ± 0.28 pp (wins=4, ties=26, losses=0)

## F_ModerateCCR (varying `target_ccr`)

| target_ccr | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0.25 | B1: G-EDF+FIFO | 0.00 ± 0.00 | 0.0 | 0.595 | 2374 |
| 0.25 | B2: G-EDF+EDFNet | 0.00 ± 0.00 | 0.0 | 0.594 | 2387 |
| 0.25 | B3: CPF+CPNet | 0.00 ± 0.00 | 0.0 | 0.595 | 4461 |
| 0.25 | B5: Static-CAE | 0.00 ± 0.00 | 0.0 | 0.595 | 4378 |
| 0.25 | P1-Core (a=0) | 0.00 ± 0.00 | 0.0 | 0.595 | 5990 |
| 0.25 | P1-Backlog (a=0.5) | 0.00 ± 0.00 | 0.0 | 0.595 | 6058 |
| 0.25 | P1-Backlog (a=1.0) | 0.00 ± 0.00 | 0.0 | 0.595 | 6249 |
| 0.4 | B1: G-EDF+FIFO | 28.06 ± 7.83 | 36.2 | 0.925 | 2586 |
| 0.4 | B2: G-EDF+EDFNet | 11.11 ± 5.50 | 9.6 | 0.920 | 2466 |
| 0.4 | B3: CPF+CPNet | 40.28 ± 6.10 | 376.1 | 0.933 | 4952 |
| 0.4 | B5: Static-CAE | 9.94 ± 5.93 | 8.3 | 0.928 | 4576 |
| 0.4 | P1-Core (a=0) | 9.17 ± 5.88 | 7.6 | 0.928 | 6495 |
| 0.4 | P1-Backlog (a=0.5) | 9.17 ± 5.88 | 7.6 | 0.928 | 6724 |
| 0.4 | P1-Backlog (a=1.0) | 9.17 ± 5.88 | 7.6 | 0.928 | 6477 |
| 0.55 | B1: G-EDF+FIFO | 91.44 ± 1.63 | 1324.1 | 0.982 | 3095 |
| 0.55 | B2: G-EDF+EDFNet | 83.89 ± 2.57 | 695.6 | 0.970 | 2905 |
| 0.55 | B3: CPF+CPNet | 97.33 ± 1.03 | 3556.0 | 0.983 | 6615 |
| 0.55 | B5: Static-CAE | 87.78 ± 2.45 | 744.4 | 0.979 | 5773 |
| 0.55 | P1-Core (a=0) | 86.83 ± 2.69 | 730.1 | 0.979 | 7710 |
| 0.55 | P1-Backlog (a=0.5) | 86.83 ± 2.69 | 730.1 | 0.979 | 7819 |
| 0.55 | P1-Backlog (a=1.0) | 86.83 ± 2.69 | 730.1 | 0.979 | 7814 |
| 0.7 | B1: G-EDF+FIFO | 95.56 ± 0.94 | 2952.3 | 0.988 | 3180 |
| 0.7 | B2: G-EDF+EDFNet | 90.56 ± 1.30 | 1632.0 | 0.980 | 3044 |
| 0.7 | B3: CPF+CPNet | 99.00 ± 0.46 | 5503.3 | 0.989 | 6796 |
| 0.7 | B5: Static-CAE | 94.00 ± 1.22 | 1737.4 | 0.987 | 6080 |
| 0.7 | P1-Core (a=0) | 92.78 ± 1.36 | 1712.9 | 0.987 | 7659 |
| 0.7 | P1-Backlog (a=0.5) | 92.78 ± 1.36 | 1712.9 | 0.987 | 7956 |
| 0.7 | P1-Backlog (a=1.0) | 92.78 ± 1.36 | 1712.9 | 0.987 | 7740 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `target_ccr=0.25`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)
- `target_ccr=0.4`: -0.78 pp ± 0.56 pp (wins=8, ties=21, losses=1)
- `target_ccr=0.55`: -0.94 pp ± 0.60 pp (wins=9, ties=21, losses=0)
- `target_ccr=0.7`: -1.22 pp ± 0.56 pp (wins=15, ties=15, losses=0)

## G_Locality (varying `comm_mode`)

| comm_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| AlwaysNetwork | B1: G-EDF+FIFO | 99.61 ± 0.26 | 12565.7 | 0.996 | 4580 |
| AlwaysNetwork | B2: G-EDF+EDFNet | 97.56 ± 0.51 | 7113.1 | 0.993 | 4204 |
| AlwaysNetwork | B3: CPF+CPNet | 100.00 ± 0.00 | 15819.7 | 0.996 | 9743 |
| AlwaysNetwork | B5: Static-CAE | 99.94 ± 0.11 | 7751.9 | 0.996 | 8438 |
| AlwaysNetwork | P1-Core (a=0) | 99.78 ± 0.21 | 7651.5 | 0.996 | 11165 |
| AlwaysNetwork | P1-Backlog (a=0.5) | 99.78 ± 0.21 | 7651.8 | 0.996 | 10881 |
| AlwaysNetwork | P1-Backlog (a=1.0) | 99.78 ± 0.21 | 7652.2 | 0.996 | 10953 |
| LocalityAware | B1: G-EDF+FIFO | 79.11 ± 1.15 | 603.4 | 0.983 | 3230 |
| LocalityAware | B2: G-EDF+EDFNet | 67.72 ± 1.29 | 325.5 | 0.980 | 2861 |
| LocalityAware | B3: CPF+CPNet | 66.67 ± 1.59 | 1415.0 | 0.984 | 6903 |
| LocalityAware | B5: Static-CAE | 69.17 ± 1.28 | 339.4 | 0.980 | 6248 |
| LocalityAware | P1-Core (a=0) | 69.17 ± 1.28 | 339.4 | 0.980 | 9444 |
| LocalityAware | P1-Backlog (a=0.5) | 69.17 ± 1.28 | 339.7 | 0.980 | 9550 |
| LocalityAware | P1-Backlog (a=1.0) | 69.61 ± 1.42 | 340.4 | 0.980 | 9776 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `comm_mode=AlwaysNetwork`: -0.17 pp ± 0.18 pp (wins=3, ties=27, losses=0)
- `comm_mode=LocalityAware`: +0.00 pp ± 0.00 pp (wins=0, ties=30, losses=0)

## H_Channels (varying `num_channels`)

| num_channels | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | B1: G-EDF+FIFO | 99.50 ± 0.28 | 12568.1 | 0.996 | 5058 |
| 1 | B2: G-EDF+EDFNet | 97.28 ± 0.48 | 7110.6 | 0.993 | 4595 |
| 1 | B3: CPF+CPNet | 100.00 ± 0.00 | 15819.5 | 0.996 | 10804 |
| 1 | B5: Static-CAE | 99.94 ± 0.11 | 7746.0 | 0.996 | 9356 |
| 1 | P1-Core (a=0) | 99.67 ± 0.29 | 7645.4 | 0.996 | 11789 |
| 1 | P1-Backlog (a=0.5) | 99.67 ± 0.29 | 7645.4 | 0.996 | 11574 |
| 1 | P1-Backlog (a=1.0) | 99.67 ± 0.29 | 7645.4 | 0.996 | 12025 |
| 2 | B1: G-EDF+FIFO | 96.94 ± 0.87 | 3765.6 | 0.986 | 3751 |
| 2 | B2: G-EDF+EDFNet | 92.11 ± 0.89 | 2113.3 | 0.971 | 3391 |
| 2 | B3: CPF+CPNet | 99.61 ± 0.30 | 6322.3 | 0.989 | 7715 |
| 2 | B5: Static-CAE | 96.56 ± 0.99 | 2314.8 | 0.986 | 6814 |
| 2 | P1-Core (a=0) | 95.67 ± 1.07 | 2267.1 | 0.986 | 8841 |
| 2 | P1-Backlog (a=0.5) | 95.67 ± 1.07 | 2267.1 | 0.986 | 8641 |
| 2 | P1-Backlog (a=1.0) | 95.67 ± 1.07 | 2267.1 | 0.986 | 9063 |
| 4 | B1: G-EDF+FIFO | 21.61 ± 6.71 | 26.3 | 0.887 | 2756 |
| 4 | B2: G-EDF+EDFNet | 12.06 ± 4.39 | 10.8 | 0.883 | 2650 |
| 4 | B3: CPF+CPNet | 28.72 ± 6.86 | 264.0 | 0.897 | 5573 |
| 4 | B5: Static-CAE | 5.11 ± 4.57 | 4.2 | 0.893 | 5283 |
| 4 | P1-Core (a=0) | 4.33 ± 4.43 | 3.4 | 0.894 | 7906 |
| 4 | P1-Backlog (a=0.5) | 4.28 ± 4.43 | 3.5 | 0.894 | 7714 |
| 4 | P1-Backlog (a=1.0) | 4.44 ± 4.42 | 3.6 | 0.894 | 7822 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `num_channels=1`: -0.28 pp ± 0.28 pp (wins=4, ties=26, losses=0)
- `num_channels=2`: -0.89 pp ± 0.46 pp (wins=12, ties=18, losses=0)
- `num_channels=4`: -0.78 pp ± 0.75 pp (wins=8, ties=19, losses=3)

## I_Preemption (varying `exec_mode`)

| exec_mode | Policy | DMR (%) ±95% CI | Mean Tard. (us) | Net Util | Wall (us) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| NonPreemptive | B1: G-EDF+FIFO | 59.22 ± 8.66 | 154.4 | 0.951 | 2687 |
| NonPreemptive | B2: G-EDF+EDFNet | 40.78 ± 8.95 | 63.4 | 0.941 | 2600 |
| NonPreemptive | B3: CPF+CPNet | 64.39 ± 5.47 | 871.9 | 0.959 | 6056 |
| NonPreemptive | B5: Static-CAE | 43.39 ± 9.90 | 64.7 | 0.952 | 5290 |
| NonPreemptive | P1-Core (a=0) | 42.17 ± 10.08 | 61.9 | 0.953 | 7829 |
| NonPreemptive | P1-Backlog (a=0.5) | 42.22 ± 10.11 | 61.9 | 0.953 | 7800 |
| NonPreemptive | P1-Backlog (a=1.0) | 42.22 ± 10.11 | 61.9 | 0.953 | 7864 |
| Preemptive | B1: G-EDF+FIFO | 59.33 ± 8.26 | 153.9 | 0.950 | 2698 |
| Preemptive | B2: G-EDF+EDFNet | 40.67 ± 8.83 | 63.8 | 0.941 | 2759 |
| Preemptive | B3: CPF+CPNet | 64.72 ± 5.52 | 869.3 | 0.960 | 5702 |
| Preemptive | B5: Static-CAE | 43.17 ± 9.91 | 64.2 | 0.952 | 5623 |
| Preemptive | P1-Core (a=0) | 41.56 ± 10.05 | 61.4 | 0.953 | 8082 |
| Preemptive | P1-Backlog (a=0.5) | 41.61 ± 10.03 | 61.5 | 0.953 | 8175 |
| Preemptive | P1-Backlog (a=1.0) | 41.56 ± 10.05 | 61.4 | 0.953 | 8028 |

**Paired `P1-Core - B5_StaticCAE` ΔDMR (negative = P1 better):**
- `exec_mode=NonPreemptive`: -1.22 pp ± 0.89 pp (wins=15, ties=10, losses=5)
- `exec_mode=Preemptive`: -1.61 pp ± 0.88 pp (wins=17, ties=11, losses=2)
