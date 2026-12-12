# Final Project 3: Acequia Water Manager Simulator

ECE 231L, University of New Mexico

## Team Members:

- Radhesh Patel.
- Nay San Htut.

## Overview:

This project controls a simulated acequia (traditional irrigation canal) so that every resident gets enough water. The canal is a straight line with a head gate from the river, 2 check gates, and 6 turnouts that each feed one resident:

```
HG-0 ---TO-1A---TO-1B---TO-1C---> CHK-1 ---TO-2A---TO-2B---> CHK-2 ---TO-3A--->
```

- **Head gate (HG-0):** connects the river to the canal. The simulator controls it, not us.
- **Check gates (CHK-1, CHK-2):** the larger gates between canal reaches. They control how much water moves downstream and how high the water level gets.
- **Turnouts (TO-1A to TO-3A):** the smaller gates that move water from the canal to one resident each.

Each resident needs 110 m³. The simulation runs in 10-second steps for at most 100 steps and stops when every resident is satisfied or the steps run out. Scoring rewards satisfying every resident, and penalizes unmet demand, seepage loss, and each step used.

## How the code works:

All of our logic is in `solveProblems()` in `StudentSolution.cpp`. It loops until all residents are satisfied or steps run out. In each pass it:

1. Sets both check gates to fully open, so water keeps moving downstream.
2. Checks each resident. If a resident still needs water, their turnout is set to fully open. Once they have received 110 m³, their turnout is closed.
3. Calls `manager.step()` to advance the simulation by one 10-second step.

Two helper functions keep this short:

- `findResident(manager, name)` looks up a resident by name.
- `controlTurnout(manager, ctrl, gateId, resName, opening)` opens or closes one turnout depending on whether its resident is satisfied.

Closing each turnout as soon as its resident is done saves water for the downstream residents and avoids wasting it. We only use `GateController` functions (`setOpening`, `closeGate`) and our own helper functions. `acequia_manager.h` is unchanged.

### Why the check gates stay open:

We tested holding the check gates partly closed at the start to build up water depth, trying many opening values and durations. Keeping them fully open always scored the same or better. The flow is limited by the river, the head gate, and the canal itself, so the score can't go much higher than what we have.

## Results:

| Metric | Value |
|---|---|
| Residents satisfied | 6 / 6 |
| Steps used | 26 / 100 |
| Total unmet demand | 0.0 m³ |
| Total seepage loss | 15.0 m³ |
| Final score | 983.2 |

## How to build and run

```
g++ -std=c++17 SimulatorMain.cpp StudentSolution.cpp -o sim
./sim run
```

Running `./sim` with no argument only prints the initial state.

## Files

| File | Purpose |
|---|---|
| `StudentSolution.cpp` | Our gate control logic (the only file we modified) |
| `SimulatorMain.cpp` | Starts the simulation and prints the final result (provided) |
| `acequia_manager.h` | Simulation model: river, canal, gates, residents, scoring (provided, unchanged) |
| `gate_controller.h` | Gate control functions (provided) |

## Field trip observations

We visited a local acequia in the South Valley. Our 3-slide PowerPoint (submitted with the code) covers three findings and how each could make the simulation more realistic.

**1. Gates are operated by hand.** The check gates and turnouts are wooden slide gates raised by turning a threaded stem, so someone has to stand at each gate and adjust it. Changes happen gradually, which matches the simulator's gate ramp speed. A dark stain band on the boards suggests normal water sits below the top of the wall, which could help set realistic sill heights and maximum openings.

**2. The canal is an earthen channel with check structures.** The canal is a trapezoid-shaped dirt channel with sloped banks and a bare earth bed, with wooden gate structures along it. This matches how the simulator models each reach as a trapezoid, and the rough earthen bed fits its roughness value. The check gates raise the water level so downstream turnouts can draw water.

**3. Water can escape through the soil.** We saw animal burrow holes, a large soil mound next to a gate structure, and cracked dry soil with a white crust that looks like mineral residue. These point to seepage losses along the earthen banks. In a more realistic simulation, seepage would vary by reach and be worse near burrows and cracks, and finishing deliveries sooner would mean less water lost.

## Thank You All.
