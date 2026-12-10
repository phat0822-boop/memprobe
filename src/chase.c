/* ===========================================================================
 *  chase.c  --  THE CORE OF THE PROJECT. THIS FILE IS YOURS TO WRITE.
 *
 *  Two functions. Everything else in the repository already works.
 * ======================================================================== */
#include "memprobe.h"
#include <stdlib.h>

void *build_chain(void *buf, size_t n_nodes, size_t stride)
{
    if (n_nodes == 0 || buf == NULL || stride < sizeof(void *))
        return NULL;

    /* Create index array */
    size_t *order = malloc(n_nodes * sizeof(size_t));
    if (order == NULL)
        return NULL;

    for (size_t i = 0; i < n_nodes; i++)
        order[i] = i;

    /* Sattolo's algorithm */
    for (size_t i = n_nodes - 1; i > 0; i--) {
        size_t j = rand() % i;

        size_t tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }

    /* Connect nodes according to shuffled order */
    char *base = (char *)buf;

    for (size_t i = 0; i < n_nodes - 1; i++) {
        void **curr = (void **)(base + order[i] * stride);
        void *next  = (void *)(base + order[i + 1] * stride);
        *curr = next;
    }

    /* Last node points back to first */
    void **last = (void **)(base + order[n_nodes - 1] * stride);
    *last = (void *)(base + order[0] * stride);

    void *start = (void *)(base + order[0] * stride);

    free(order);
    return start;
}



double chase_ns_per_access(void *start, size_t n_accesses)
{
    if (start == NULL || n_accesses == 0)
        return 0.0;

    const int trials = 5;
    double best_ns = 1e100;

    for (int t = 0; t < trials; t++){
        void *p = start;

        /* Warm up */
        for (size_t i = 0; i < n_accesses; i++)
            p = *(void **)p;

        double begin = now_seconds();

        /* Timed pointer chasing */
        p = start;
        for (size_t i = 0; i < n_accesses; i++)
            p = *(void **)p;

        /* Compiler barrier from starter code */
        __asm__ volatile("" : : "r"(p) : "memory");

        double end = now_seconds();

        double ns_per_access =
            (end - begin) * 1e9 / (double)n_accesses;

        if (ns_per_access < best_ns)
            best_ns = ns_per_access;
    }

    return best_ns;
}
