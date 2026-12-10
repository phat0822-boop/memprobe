/* ===========================================================================
 *  line.c -- cache line size by stride sweep.   YOU IMPLEMENT cmd_line.
 *
 *  IDEA: allocate a buffer bigger than the last-level cache. Chase it with
 *  node spacing (stride) of 4, 8, 16 ... 1024 bytes. While the stride is
 *  SMALLER than a cache line, several nodes share one line and one miss, so
 *  the cost per access is low. Once the stride reaches the line size, every
 *  access needs its own line. The curve flattens there.
 *
 *  WHAT YOU EXPECT TO SEE: a rise that levels off at 64 bytes on x86-64 and
 *  on most Arm server parts, and at 128 bytes on Apple Silicon. Do not
 *  assume -- measure it, then compare with what `memprobe verify` reports.
 *
 *  WRITE one CSV row per stride:   stride_bytes,ns_per_access,reps
 * ======================================================================== */
#include "memprobe.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int cmd_line(const char *csv_path)
{
    FILE *csv = open_csv(csv_path,
                         "stride_bytes,ns_per_access,reps");

    if (csv_path && !csv)
        return 1;

    /* Seed randomization once */
    srand((unsigned)time(NULL));

    const size_t working_set = 256UL * 1024 * 1024; /* 256 MiB */

    for (size_t stride = 8; stride <= 1024; stride *= 2) {

        size_t n_nodes = working_set / stride;

        if (n_nodes < 2)
            continue;

        void *buf = malloc(n_nodes * stride);
        if (!buf) {
            perror("malloc");

            if (csv)
                fclose(csv);

            return 1;
        }

        void *start = build_chain(buf, n_nodes, stride);

        if (!start) {
            fprintf(stderr,
                    "build_chain failed for stride %zu\\n",
                    stride);
            free(buf);
            continue;
        }

        /*
         * One full traversal of the chain.
         * chase_ns_per_access() performs the
         * warm-up and five timing trials.
         */
        size_t reps = n_nodes;

        double ns = chase_ns_per_access(start, reps);

        printf("%4zu,%.6f,%zu\\n",
               stride,
               ns,
               reps);

        if (csv) {
            fprintf(csv,
                    "%zu,%.6f,%zu\\n",
                    stride,
                    ns,
                    reps);
        }

        free(buf);
    }

    if (csv)
        fclose(csv);

    return 0;
}
