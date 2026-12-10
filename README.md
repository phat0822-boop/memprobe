# memprobe — Memory Hierarchy Measurement

This repository contains the **CS 321 Computer Architecture** memory measurement project.

The project compares memory behavior on three processor architectures:

- x86-64 Linux
- ARM64 Linux
- Apple Silicon (arm64-apple)

## Project status

This repository is the project workspace. The measurement implementation, experimental runs, plots, and final analysis must be completed from the course template and from measurements you personally run.

## Required project structure

```text
memprobe/
├── .github/
│   └── workflows/
├── src/
├── scripts/
├── data/
├── site/
├── Makefile
├── REPORT.md
└── README.md
```

## Getting started

1. Compare this repository with the official **memprobe** template linked in Canvas. Copy or re-create the course-provided starter files; this README is not a replacement for the template.
2. Enable GitHub Actions in the repository.
3. Complete the required measurement functions in `src/chase.c` yourself, following the assignment guide.
4. Run the course CI workflow and confirm the x86-64 Linux, ARM64 Linux, and Apple Silicon jobs.
5. Run the measurement workflow and commit the data produced by the actual runs.
6. Repeat measurements at least five times, as required by the assignment.
7. Run the analysis workflow to generate the summary and comparison plot.
8. Write the 1,500–2,500 word report using your own measured results.
9. Create the required `v1.0.0` release after the project is complete.

## Experimental data integrity

Only place real output from completed workflow runs in `data/`. Keep all runs, including noisy or unsuccessful measurements, and document their timestamps and commit identifiers as required by the course guide. Do not invent or manually fabricate measurements.

## Academic integrity and AI disclosure

The course guide requires the two measurement functions and the analysis to be independently authored. AI assistance must not write those required portions. AI may be used for permitted grammar assistance after an independent attempt, and any permitted use must be disclosed in the README according to the instructor's directions.

## Report

Use `REPORT.md` for the final report. Do not insert estimated or illustrative values as experimental findings. Every reported measurement should be traceable to a committed run in `data/`.
