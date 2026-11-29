# A01 — Phasors, complex impedance, RC low-pass
Date: 26 Nov 2026
Time spent:
Verification level: [SIM]

## Goal
Predict RC filter gain and phase by hand, then confirm in Falstad.

## Prediction (written BEFORE running)
(table: f, f/fc, |H|, dB, phase, for fc/10, fc, 10fc)

## Setup
R = 10 kΩ, C = 10 nF, fc = 1591.5 Hz. Circuit files in sim/.

## Result
707, 

## Prediction vs result: why they differ
(5 µs time step limits lag measurement to ±5 µs)

## Break-it experiment
Swapped R and C → high-pass. H = jωRC/(1+jωRC). (your measured results)

## What broke and how I fixed it
mostly it was my rounding to early making the rest of the results a little bit off

## One thing I can now explain without notes
capacitance changes with frequency

## Files in this folder
sim + screenshot schematic