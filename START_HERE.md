# Start here

The official starter files from the Canvas ZIP have been copied into this
repository. The starter build was tested locally with warnings treated as
errors; the program compiled, and `sizes` and `verify` both ran.

## Your required implementation work

1. In `src/chase.c`, implement `build_chain` using Sattolo's algorithm.
2. In `src/chase.c`, implement `chase_ns_per_access` with a warm-up pass,
   a compiler barrier, at least five timed repetitions, and the minimum result.
3. In `src/line.c`, implement `cmd_line`: the stride sweep from 4 through
   1024 bytes and its CSV output.
4. In `src/levels.c`, implement `cmd_levels`: the working-set sweep from
   1 KiB through 256 MiB, multiplying by 1.25, and its CSV output.

The course guide specifically says the two `chase.c` functions and the
written analysis must be your own work. The two sweep TODOs are also left
unimplemented in the supplied starter source. You must be able to explain
every line you submit.

## After implementation

1. Open the Actions tab and confirm the `ci` workflow passes on all three
   architectures: x86-64 Linux, ARM64 Linux, and Apple Silicon.
2. Run **Actions → measure → Run workflow**. The workflow builds on all three
   architectures and commits the real results under `data/`.
3. Run the measurement at least five times, at different times/days, keeping
   all runs.
4. Run **Actions → analyze → Run workflow** to generate `site/summary.md`
   and `site/plots/`.
5. Write the 1,500–2,500 word `REPORT.md` using your own committed data.
   Include the comparison figure, AMAT calculation, and limitations.
6. Publish the final release with tag `v1.0.0`.

## AI assistance disclosure

ChatGPT assisted with repository setup, file organization, and documentation.
It did not write the benchmark measurement functions, generate measurements,
or produce the student's interpretation of results.
