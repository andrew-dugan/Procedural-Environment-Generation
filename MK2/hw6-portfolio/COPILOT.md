# GitHub portfolio update

Open the existing hw6 folder in VS Code. In Copilot Chat, choose Agent mode, attach this file and send the following message.

> Follow COPILOT.md to update my project README now. Use the supplied charts, verify the build instructions against my source, and complete every step possible with the available media.

## Instructions for Copilot

Work in the folder containing this file. Preserve existing user edits. Update only the project README and the two optional media outputs described below. Do not commit, push, change dependencies, modify the original C++ code or run the six-hour suite.

1. Read the existing README, Makefile, src/Run.cpp, src/Tester.cpp and relevant generator code. If the only README is extensionless, move it to README.md and retain the content while editing. If multiple READMEs exist, use README.md. If none exists, create README.md.
2. Write for a recruiter and a C++ engineer. Use the title “Procedural Environment Generation and Pathfinding”. Open with two sentences explaining the 100 × 100 grid, random rectangles, A* reachability checks and rejection of invalid maps. Remove assignment framing. Preserve the AI disclosure, workbook link and any credits.
3. Put a real simulation GIF immediately after the overview if available. Follow with a short Key Findings section. The two experiments collected 32,000 valid environments across 7 patrol settings and 25 obstacle settings, 1,000 per setting. With six patrol points, going from 0 to 24 obstacles increased mean generation time from 120.29 ms to 3,294.26 ms (27.4×) while mean shortest path length rose 11.5%. Validity fell from 100% to 3.38%. Present these as measured results.
4. Keep a concise feature list, environment comparison if available, build commands, experiment table and results. Match requirements and target names to the actual files. Verify the SFML major version. Avoid promising that a generic package install supplies SFML 3. Distinguish reported experiments from what the current tester reproduces. Check whether it prints to stdout or writes files directly. Never claim make test reproduces both experiments unless supported by the current source.
5. Insert these four supplied charts once each in the indicated sections. Use relative paths from README.md, one short interpretation per figure, and no gallery of duplicates.

Patrol-point results, with 10 fixed obstacles

![Mean attempts rose from 1.63 to 4.16 as required patrol points increased from zero to six](docs/images/patrol-points.png)

Obstacle results, with six fixed patrol points

![Mean generation time rose from 120 to 3,294 milliseconds at 24 obstacles](docs/images/generation-time.png)

Environment structure

![Mean shortest path increased from 113.14 to 126.19 grid units](docs/images/shortest-path.png)

Validity results

![The share of generated maps passing validation fell from 100% to 3.38%](docs/images/validity-rate.png)

6. Put regression equations, detailed variability and maxima inside a Markdown details block with a summary and blank lines around its content. Explain that the spread of the mean obstacle area across maps shrinks as obstacle count increases. Validity equals accepted maps divided by total attempts. Keep first-attempt success separate unless verified by counting trials with one attempt. Describe node counts as reported counts if overlap accounting is uncertain. Include a short limitations paragraph about rejection costs and unstructured layouts. Label potential improvements as future work.
7. Retain one [workbook link](https://docs.google.com/spreadsheets/d/1aPvitMuhFKXlemo2-0MyBBZ5W3eplMGQATfAVgcdTek/edit?usp=sharing). Charts use the displayed values from Patrol - Summary Averages, Obstacle - Averages and SD, and Appendix E - Validity Rates. Do not publish private links to other files or change sharing settings.

## Optional simulation media

Use existing genuine project captures if available. For new captures, use only the simulation window. If supported locally, build an isolated temporary copy with the original assets. Capture a 6–8 second clip showing agent behavior. For each comparison image, use the same camera and six patrol points, varying only the obstacle count in the temporary copy. Rebuild between settings. Verify the count passed to the generator. Never edit the working source for captures.

With FFmpeg available, from hw6 run either command below using actual paths. Screenshots must be ordered 0, 8, 16, 24. The script refuses to overwrite prior results.

    bash docs/build-media.sh gif /path/to/clip.mp4
    bash docs/build-media.sh grid /path/to/0.png /path/to/8.png /path/to/16.png /path/to/24.png

Only embed the following lines when the corresponding files exist and display correctly.

![Hunter and Runner moving through a generated environment](docs/images/simulation.gif)

![Generated maps with 0, 8, 16 and 24 obstacles in reading order](docs/images/environments.png)

If capture is unavailable, finish the README with the four PNGs. Omit missing references and placeholders. Tell the user exactly which captures remain and how to supply them. Never simulate results or substitute unrelated visuals.

## Verification

Check every local image path with case-sensitive spelling. Check Markdown rendering and the diff for broken links, duplicated sections, escaped headings or trailing backslashes. Report changed files and any mismatch between experiments and the current tester. COPILOT.md is a local handoff file and can be excluded from the public commit.
