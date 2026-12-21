# Procedural Environment Generation and Pathfinding

A C++ simulation generates randomized rectangular obstacles on a 100 × 100 grid, then uses A* reachability checks to test whether the Hunter and Runner and all required patrol points remain connected. Invalid maps are rejected and regenerated until a valid environment is produced.

## Key Findings

Across two reported experiments, 32,000 valid environments were collected across 7 patrol-point settings and 25 obstacle-count settings, with 1,000 valid environments per setting. With six patrol points, increasing the obstacle count from 0 to 24 raised mean generation time from 120.29 ms to 3,294.26 ms (27.4×) and mean Hunter-to-Runner path length by 11.5%. Validation acceptance fell from 100% to 3.38%.

## Features

- Procedural placement and sizing of rectangular obstacles
- 100 × 100 navigation graph with A* search
- Reachability validation for Hunter, Runner, and patrol points
- SFML rendering of generated environments and agent behavior
- Automated collection of generation attempts, runtime, graph size, path length, and obstacle area

## Project Structure

| Path | Purpose |
| --- | --- |
| `src/Run.cpp` | Interactive SFML simulation |
| `src/Tester.cpp` | Automated obstacle experiment for current source |
| `lib/generator.h` | Environment generation and reachability validation |
| `lib/aStar.h` | A* graph search |
| `lib/Env.h` | Grid and obstacle representation |
| `Makefile` | Build and run targets |
| Google Sheets workbook | Raw data, statistics, regressions, and charts |

## Build and Run

Requirements:

- C++17-compatible compiler
- SFML 3 development libraries
- GNU Make

The source uses SFML 3 APIs. Package names and availability vary by operating system and distribution; verify that the installed development package provides SFML 3 before building. For example, a generic Debian/Ubuntu package install must not be assumed to provide SFML 3.

```bash
make
make run
```

`make run` launches the interactive simulation. `make clean` removes `Run` and `Tester`.

## Experiments

The reported data differs from the current tester.

| Parameter | Reported patrol-point experiment | Reported obstacle experiment | Current `Tester.cpp` |
| --- | --- | --- | --- |
| Patrol points | 0–6 | 6 | 6 |
| Obstacles | 10 | 0–24 | 16–24 |
| Configurations | 7 | 25 | 9 |
| Valid environments per configuration | 1,000 | 1,000 | 1,000 |

```bash
make test
```

The current tester fixes six patrol points and prints 1,000 valid environments each for 16 through 24 obstacles to stdout. It does not loop over patrol-point counts, cover 0–15 or 25 obstacles, or write output files directly.

## Patrol-Point Results

In the first reported experiment, the obstacle count remained fixed at 10 while the required patrol-point count increased from 0 to 6.

![Mean attempts rose from 1.63 to 4.16 as required patrol points increased from zero to six](docs/images/patrol-points.png)

The chart shows the measured cost of stronger reachability requirements: mean generation attempts rose from 1.63 to 4.16 as the patrol count increased.

## Obstacle Results

In the second reported experiment, six patrol points remained fixed while the obstacle count increased from 0 to 24.

![Mean generation time rose from 120 to 3,294 milliseconds at 24 obstacles](docs/images/generation-time.png)

Generation time grew sharply as added obstacles reduced the free grid and made repeated validation more expensive.

### Environment Structure

![Mean shortest path increased from 113.14 to 126.19 grid units](docs/images/shortest-path.png)

The mean shortest Hunter-to-Runner path increased from 113.14 to 126.19 grid units, a measured rise of 11.5% across the 0–24 obstacle range.

The reported mean remaining graph node count decreased nearly linearly from 10,000 to approximately 6,730. Graph counts are reported values because overlapping rectangles can obscure the exact number of uniquely impacted or still navigable nodes.

### Validity

![The share of generated maps passing validation fell from 100% to 3.38%](docs/images/validity-rate.png)

Validity is accepted maps divided by total generated attempts. It fell from 100% at zero obstacles to 3.38% at 24 obstacles, showing that random placement became much less likely to satisfy reachability requirements.

<details>
<summary>Detailed variability and regression results</summary>


In the patrol-point experiment, mean generation attempts increased from 1.634 to 4.163; mean generation time increased from 216.45 ms to 547.78 ms. Standard deviations rose from 1.05 to 3.60 attempts and from 149.41 ms to 487.26 ms. Maximum observed attempts increased from 11 to 27, and maximum generation time increased from 1,655 ms to 4,090 ms.

In the obstacle experiment, mean generation attempts increased from 1 to 29.598 and mean generation time from 120.29 ms to 3,294.26 ms. Standard deviations increased from 0 to 28.19 attempts and from 25.71 ms to 3,117.78 ms. Mean obstacle area remained near 101 square grid cells. The spread of the mean obstacle area across maps shrank as obstacle count increased: its standard deviation fell from 89.90 at one obstacle to 18.05 at 24 obstacles, following approximately `SD(n) = 87.4n^-0.501` with R-squared approximately 0.996.

Reported regression summaries include:

- Remaining graph nodes: `N(x) = -136.10x + 9998.33`, R-squared approximately 0.99994
- Mean shortest path: approximately linear, with about 0.54 grid units per obstacle and R-squared approximately 0.998
- Generation time: `T(n) = 152e^(0.127n)`, R-squared approximately 0.997
- Validity: `V(x) = e^-0.14x`, representing approximately a 13.1% relative decrease per added obstacle


</details>

## Limitations and Future Work

Repeatedly rejecting generated maps makes validation increasingly expensive and can produce unstructured layouts with overlapping obstacles. The reported measurements describe these specific random-rectangle experiments rather than a general guarantee about every map or hardware configuration.

Future work could include faster rejection and graph-update strategies, controlled obstacle overlap, more diverse layout constraints, and full reproducible automation for every reported experiment.

## Data and Analysis

The accompanying [Google Sheets workbook](https://docs.google.com/spreadsheets/d/1aPvitMuhFKXlemo2-0MyBBZ5W3eplMGQATfAVgcdTek/edit?usp=sharing) contains raw experimental data, descriptive statistics, regression analysis, and charts.

## AI-Assisted Development

ChatGPT assisted with large-scale data processing, spreadsheet automation, statistical interpretation, and technical documentation. The experimental design, implementation, and evaluation were directed and reviewed by the author.
