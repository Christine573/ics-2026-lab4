/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    int write_allocate;
    int s, E, count, i, all_hit;
    int policy, trial, hit_count;
    unsigned int stride;
    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);
    
    stride = 1u << (b + 9);
    E = 0;

    for (count = 1; count <= 17; count++) {
        cache_flush();

        for (i = 0; i < count; i++)
            cache_load((unsigned int)i * stride);

        all_hit = 1;
        for (i = 0; i < count; i++) {
            if (!cache_load((unsigned int)i * stride))
                all_hit = 0;
        }

        if (!all_hit) {
            E = count - 1;
            break;
        }
    }

    
    for (s = 0; s <= 9; s++) {
        stride = 1u << (b + s);
        cache_flush();

        for (i = 0; i <= E; i++)
            cache_load((unsigned int)i * stride);

        all_hit = 1;
        for (i = 0; i <= E; i++) {
            if (!cache_load((unsigned int)i * stride))
                all_hit = 0;
        }

        if (!all_hit)
            break;
    }    
        policy = POLICY_LRU;

    
    if (E > 1) {
        hit_count = 0;
        stride = 1u << (b + s);

        for (trial = 0; trial < 256; trial++) {
            cache_flush();

            
            for (i = 0; i < E; i++)
                cache_load((unsigned int)i * stride);

            
            cache_load(0);
            cache_load((unsigned int)E * stride);

            if (cache_load(0))
                hit_count++;
        }

        if (hit_count == 256)
            policy = POLICY_LRU;
        else if (hit_count == 0)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, write_allocate);
}
