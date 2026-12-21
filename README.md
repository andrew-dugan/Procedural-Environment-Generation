# Procedural Environment Generation and Pathfinding

This C++17 simulation generates maps for two autonomous agents, a Hunter and a Runner. It places random rectangular obstacles on a 100 Ã— 100 grid, then uses A* to check that the agents can reach each other and all required patrol points are accessible. If a check fails, the generator discards the map and tries again.

The SFML 3 simulation shows the agents navigating each accepted map. A separate benchmark measures how obstacle density and patrol requirements affect the cost of generating one.

## Key findings

Across **32,000 valid maps**, the largest increase in generation time came with a sharp rise in rejected maps. With six patrol points and 24 obstacles, the generator needed nearly **30 attempts per valid map**, while the shortest route between agents grew by just **11.5%**.

| Metric | 0 obstacles | 24 obstacles |
| --- | ---: | ---: |
| Mean generation time per valid map | 120.29 ms | 3,294.26 ms |
| Mean attempts per valid map | 1.00 | 29.60 |
| Maps passing validation | 100% | 3.38% |
| Mean shortest path | 113.14 grid units | 126.19 grid units |

[Explore the raw data, charts, and regression results in Google Sheets](https://docs.google.com/spreadsheets/d/1aPvitMuhFKXlemo2-0MyBBZ5W3eplMGQATfAVgcdTek/edit?usp=sharing)

## Build and run

Install a C++17 compiler, GNU Make, and the SFML 3 development libraries. The Makefile uses `g++` and links the SFML graphics, window, and system modules.

From the directory containing the Makefile, build both executables and launch the simulation.

```bash
make
make run
```

| Command | Action |
| --- | --- |
| `make run` | Launch the interactive SFML simulation |
| `make test` | Run the current obstacle benchmark and print measurements to standard output |
| `make clean` | Remove the `Run` and `Tester` executables |

To save the benchmark output without including Make's command echo, run the compiled tester directly.

```bash
./Tester > results.txt
```

## Experimental design

Each experiment varied one parameter and collected 1,000 valid maps per setting. Rejected candidates counted toward generation attempts and elapsed time.

| Experiment | Patrol points | Obstacles | Valid maps |
| --- | ---: | ---: | ---: |
| Patrol requirements | 0â€“6 | 10 | 7,000 |
| Obstacle density | 6 | 0â€“24 | 25,000 |

**Reproducing the results.** The current `src/Tester.cpp` runs the last nine obstacle settings, from 16 through 24, with six patrol points. It produces measurements for 9,000 valid maps. Repeating the full study requires changing the parameter loops to cover both ranges above.

## Results

### How much do additional patrol points cost?

With 10 obstacles on every map, increasing the number of required patrol points from zero to six raised mean generation time from **216 ms to 548 ms**. The reported graph size stayed between roughly 8,558 and 8,635 nodes on average. Adding destinations made it harder for a map to pass validation even though the obstacle count stayed fixed.

![Mean generation attempts rose from 1.63 to 4.16 as required patrol points increased from zero to six.](docs/images/patrol-points.png)

### Why does generation slow down as obstacles increase?

With six patrol points fixed, mean generation time rose **27.4Ã—** over the tested range. The time includes every rejected candidate before the generator finds a valid map.

![Mean generation time rose from 120 ms to 3,294 ms as obstacle count increased from zero to 24.](docs/images/generation-time.png)

At 24 obstacles, the generator evaluated **29,598 candidates to produce 1,000 valid maps**. The acceptance rate is the number of valid maps divided by the total number of candidates.

![The share of candidates passing validation fell from 100% to 3.38%.](docs/images/validity-rate.png)

### How much longer are the routes?

Among maps that passed validation, the shortest Hunter-to-Runner path grew by about **0.54 grid units per additional obstacle**. The route length increased roughly linearly, while the time needed to generate a valid map rose much faster.

![Mean shortest path length increased from 113.14 to 126.19 grid units.](docs/images/shortest-path.png)

<details>
<summary>Variability and regression models</summary>

### Variability across maps

| Measurement | 0 patrol points | 6 patrol points |
| --- | ---: | ---: |
| Mean attempts | 1.634 | 4.163 |
| Standard deviation of attempts | 1.05 | 3.60 |
| Maximum attempts | 11 | 27 |
| Mean generation time | 216.45 ms | 547.78 ms |
| Standard deviation of generation time | 149.41 ms | 487.26 ms |
| Maximum generation time | 1,655 ms | 4,090 ms |

In the obstacle experiment, the standard deviation of generation time increased from 25.71 ms to 3,117.78 ms. The standard deviation of attempts increased from 0 to 28.19.

Mean obstacle area stayed near 101 grid cells. The standard deviation of **each map's average obstacle area** fell from 89.90 cells with one obstacle to 18.05 cells with 24. Averaging more obstacles made the per-map averages more consistent.

### Regression models

Here, *n* is the number of obstacles. These fits describe the observed settings. The obstacle-area model starts at one obstacle.

| Measurement | Approximate fit | RÂ² |
| --- | --- | ---: |
| Mean generation time (ms) | $152e^{0.127n}$ | 0.997 |
| Acceptance rate (fraction) | $e^{-0.14n}$ | â€” |
| Mean reported graph nodes | $9998.33 - 136.10n$ | 0.99994 |
| Mean shortest path length | Linear, +0.54 grid units per obstacle | 0.998 |
| Standard deviation of per-map mean obstacle area | $87.4n^{-0.501}$ | 0.996 |

</details>

## Limitations and next steps

Random rectangles can overlap and do not guarantee structured layouts such as rooms or corridors. The reported graph count fell from 10,000 to about 6,730 nodes. Overlapping obstacles may affect how nodes are counted, so the exact number of distinct navigable cells needs separate verification.

Two improvements would make the benchmark easier to reproduce and extend.

- Expose experiment type, parameter range, sample count, and random seed as command-line options.
- Compare the current generator with one that checks connectivity during obstacle placement. Measure whether earlier rejection saves enough work to offset the extra checks.

## Source guide

| File | Responsibility |
| --- | --- |
| [src/Run.cpp](src/Run.cpp) | SFML simulation and agent behavior |
| [src/Tester.cpp](src/Tester.cpp) | Benchmark loop and measurement output |
| [lib/generator.h](lib/generator.h) | Obstacle placement and reachability checks |
| [lib/aStar.h](lib/aStar.h) | A* pathfinding |
| [lib/Env.h](lib/Env.h) | Grid and obstacle representation |
| [Makefile](Makefile) | Build, run, test, and clean targets |

## AI assistance

I designed the experiments, implemented the simulation and benchmark, and reviewed the results. I used ChatGPT to help process the data, automate spreadsheet formatting and chart creation, interpret statistical trends, and draft and revise the documentation.
