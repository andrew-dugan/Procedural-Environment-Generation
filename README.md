# Procedural Environment Generation and Pathfinding

A C++ simulation exploring procedural environment generation, graph-based pathfinding, and the computational effects of increasing environmental complexity.

The generator places a specified number of rectangular obstacles with randomized positions and sizes on a 100 x 100 grid. It then uses A* pathfinding to verify that the Hunter and Runner can reach each other and that all required patrol points remain reachable. Invalid environments are discarded and regenerated until a valid environment is produced.

## Features

- Procedurally generates randomized rectangular obstacles
- Builds and searches a 100 x 100 navigation grid with A*
- Rejects environments that fail reachability requirements
- Visualizes the environment and agent behavior with SFML
- Measures generation attempts, runtime, validity, graph size, path length, and obstacle area

## Project Structure

| Path | Purpose |
| --- | --- |
| `src/Run.cpp` | Interactive simulation entry point |
| `src/Tester.cpp` | Automated experiment runner |
| `lib/` | Environment, graph, pathfinding, steering, and behavior-tree implementation |
| `Makefile` | Build and run commands |
| [Google Sheets workbook](https://docs.google.com/spreadsheets/d/1aPvitMuhFKXlemo2-0MyBBZ5W3eplMGQATfAVgcdTek/edit?usp=sharing) | Raw experimental data, statistics, regressions, and charts |

## Requirements

- C++17-compatible compiler
- SFML 3 development libraries
- GNU Make

On Debian/Ubuntu, install the dependencies with:

```bash
sudo apt install build-essential libsfml-dev make
```

## Build and Run

Run these commands from the repository root:

```bash
make
make run
```

`make run` launches the interactive simulation.

To run the automated experiment suite instead:

```bash
make test
```

The full experimental suite takes approximately six hours to complete.

```bash
make clean
```

Remove the generated `Run` and `Tester` executables.

## Experimental Design

Two experiments collected 32,000 valid environments to evaluate how environmental complexity affected generation performance.

| Parameter | Patrol-point experiment | Obstacle experiment |
| --- | --- | --- |
| Patrol points | 0–6 | 6 |
| Obstacles | 10 | 0–24 |
| Configurations | 7 | 25 |
| Valid environments per configuration | 1,000 | 1,000 |
| Total environments | 7,000 | 25,000 |

The test program combines the environment, generator, A* pathfinder, and six predefined patrol positions. Nested loops vary one experimental parameter while holding the other constant. For every valid environment, the program records the measurements below and writes the results to output files for analysis.

### Recorded Measurements

- Generation attempts
- Environment generation time
- Navigation graph node count
- Shortest path length from Hunter to Runner
- Average obstacle area
- Raw environment validity rate

### Analysis

Google Sheets was used to calculate averages and standard deviations and to organize the data. Linear, exponential, logarithmic, power, and polynomial regression models were compared using their R-squared values.

## Patrol-Point Results

The first experiment kept the obstacle count constant at 10 and varied the number of required patrol points from 0 to 6.

Increasing the reachability requirements generally increased both generation attempts and generation time:

- Average generation attempts increased from 1.634 to 4.163, approximately 155%.
- Average generation time increased from 216.45 ms to 547.78 ms, approximately 153%.
- The standard deviation of generation attempts increased from 1.05 to 3.60.
- The standard deviation of generation time increased from 149.41 ms to 487.26 ms.
- First-attempt success decreased from 61.2% to 24.0%.
- Maximum generation attempts increased from 11 to 27.
- Maximum generation time increased from 1,655 ms to 4,090 ms.

The number of remaining graph nodes remained relatively consistent, ranging from approximately 8,558 to 8,635 nodes. This is consistent with the constant obstacle count. Requiring more patrol points therefore made environments harder to validate without substantially changing the navigable area.

## Obstacle Results

The second experiment kept six patrol points constant and varied the obstacle count from 0 to 24.

Adding obstacles had a much stronger effect on generation cost:

- Average generation attempts increased from 1 to 29.598.
- Average generation time increased from 120.29 ms to 3,294.26 ms.
- These changes represent approximately 29.6 times as many attempts and 27.4 times as much generation time.
- Generation time followed an exponential trend described by approximately `T(n) = 152e^(0.127n)`, with R-squared approximately 0.997.
- The standard deviation of generation attempts increased from 0 to 28.19.
- The standard deviation of generation time increased from 25.71 ms to 3,117.78 ms.

### Environment Structure

The average number of remaining graph nodes decreased nearly linearly from 10,000 to approximately 6,730:

```text
N(x) = -136.10x + 9998.33
R-squared = approximately 0.99994
```

Each additional obstacle removed approximately 136 navigable nodes on average. This relationship was almost perfectly linear despite obstacles being allowed to overlap.

The average shortest Hunter-to-Runner path increased from 113.14 to 126.19 grid units, approximately 11.5%. This followed an approximately linear trend with an increase of roughly 0.54 units per obstacle and R-squared approximately 0.998.

The average obstacle area remained relatively consistent near 101 square grid cells. The standard deviation of average obstacle area decreased from 89.90 with one obstacle to 18.05 with 24 obstacles. This standard deviation followed approximately `SD(n) = 87.4n^-0.501`, with R-squared approximately 0.996. The exponent near -0.5 indicates that obstacle sizes became closer to the average as the number of obstacles increased.

## Validity Results

The percentage of raw generated environments that passed validation decreased approximately exponentially as obstacles were added:

```text
V(x) = e^-0.14x
```

The model indicates that validity decreased by approximately 13.1% relative to the previous obstacle count for each additional obstacle.

Overall, the experiments show that adding patrol points increases validation difficulty and makes generation more variable, while adding obstacles has a larger effect on generation cost, navigable area, and environment validity.

## Data and Analysis

The accompanying [Google Sheets workbook](https://docs.google.com/spreadsheets/d/1aPvitMuhFKXlemo2-0MyBBZ5W3eplMGQATfAVgcdTek/edit?usp=sharing) contains raw experimental data, descriptive statistics, regression analysis, and more than 130 charts visualizing trends across configurations.

## AI-Assisted Development

ChatGPT assisted with large-scale data processing, spreadsheet automation, statistical interpretation, and technical documentation. The experimental design, implementation, and evaluation were directed and reviewed by the author.
