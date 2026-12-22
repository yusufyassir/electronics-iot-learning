# A03 — BJT biasing and Q-point
Date:
Time spent:
Verification level: [HW+SIM]

## Goal
## Prediction (written BEFORE running)
## Setup (schematic / wiring table / commands)
## Result (calculated / simulated / measured)
## Prediction vs result: why they differ
## Break-it experiment
## What broke and how I fixed it
## One thing I can now explain without notes
## Files in this folder
## Results
| Quantity | Calculated | LTspice | Q1 | Q2 |
|---|---|---|---|---|
| V_B (V) | 1.91 | 1.78 | 1.84 | 1.85 |
| V_E (V) | 1.21 | 1.11 | 1.21 | 1.19 |
| V_C (V) | 8.12 | 8.48 | 8.10 | 8.04 |

Ic drift, 0-70 °C [SIM]: divider 13%, fixed bias 37%.
R_E shorted [HW]: V_E 0 V, V_B 0.65 V, V_C 0.02 V (saturated).