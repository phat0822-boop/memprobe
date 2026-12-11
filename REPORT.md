# memprobe: Measuring Memory Hierarchies Across Three Processor Architectures

**LeDarius Robinson** · CS 321 · Fall 2026

## Methodology

Measurements were run on x86-64 Linux, ARM64 Linux, and Apple Silicon GitHub Actions runners. Each run recorded operating-system processor and cache details. The benchmark used a randomized circular pointer chain: each node pointed to the next, and the final node to the first, making accesses depend on preceding pointer loads. Linux CPU affinity was best-effort.

The cache-line test used a 256 MiB working set and strides of 8–1,024 bytes; node count changed with stride. The cache-level test held stride at 64 bytes and increased working-set size by 1.25×, from 1 KiB to 256 MiB.

Each of the five trials began with an untimed warm-up traversal and was followed by a timed traversal using a monotonic clock. Latency (ns/access) equaled elapsed seconds × 1,000,000,000 ÷ memory accesses. The minimum trial latency, not the average, was reported. Cache-level results were also converted to estimated cycles using an assumed 3.0 GHz frequency, not a measured CPU frequency.

All available runs were collected December 10, 2026, on shared cloud runners; processor models and system load could vary.

---

## Analysis and Discussion

This project examined memory hierarchy behavior across several modern computing platforms using the `memprobe` benchmark. Measurements were collected from x86-64 Linux, ARM64 Linux, and Apple Silicon systems, with repeated runs performed where possible. The goal was to investigate cache behavior through cache-line stride experiments and cache-level latency measurements, then compare the observed performance characteristics with the cache hierarchy information reported by the operating system. Although the experiment successfully collected a substantial amount of data, the results also demonstrate the challenges of inferring underlying hardware properties from timing measurements alone, particularly when measurements are performed on shared cloud-hosted systems with varying processor models.

### Cache-Line Stride Experiment

The cache-line stride experiment attempted to identify the effect of varying memory access stride on average memory access latency. In theory, when the stride exceeds the size of a cache line, the processor can no longer fully exploit spatial locality, causing a noticeable increase in access latency. Such behavior is commonly used to estimate cache-line size.

The x86-64 Linux measurements show relatively stable latency values across all stride sizes. Depending on the specific run, measured access times generally ranged from approximately 120 ns to 165 ns. While minor variations can be observed as stride increases from 8 bytes to 1024 bytes, there is no dramatic or consistent increase at any particular stride. For example, Run 5 varies between approximately 119 ns and 127 ns, while Run 7 stays within a narrow band of roughly 147 ns to 157 ns. The absence of a clear inflection point makes it difficult to identify a cache-line boundary solely from the timing data.

ARM64 Linux produced even more unusual behavior. Early runs on the Neoverse-V3 systems show a gradual reduction in latency as stride increases. In Runs 1, 5, and 6, latency decreases substantially at larger strides, eventually dropping below 10 ns for the largest stride values. This is the opposite of what would traditionally be expected from a simple cache-line-size experiment. Runs 7 and 9, performed on different Neoverse-N2 processors, display an entirely different pattern with relatively flat latency curves and no significant drop at large strides. These differences strongly suggest that processor architecture, prefetching behavior, memory subsystem design, and virtualization effects all influence the measurements.

Apple Silicon measurements also fail to reveal a clear cache-line transition. Although the operating system reports a 128-byte cache line, measured latencies fluctuate across the stride sweep without displaying a distinctive step increase near 128 bytes. Run 1 begins near 189 ns for small strides and falls toward approximately 144 ns at 128-byte strides before rising again. Run 9 exhibits similar variability.

As a result, the stride experiment does not provide conclusive evidence for determining cache-line size on any platform. While the hardware reports cache-line sizes of 64 bytes on Linux systems and 128 bytes on Apple Silicon, the measured timing behavior does not independently verify those values. This outcome illustrates an important lesson in computer architecture experimentation: theoretical expectations often become difficult to observe directly in real systems because processors employ sophisticated hardware optimizations such as speculative execution, prefetching, out-of-order execution, and complex cache replacement policies.

### Cache-Level Latency Measurements

The cache-level experiment produced more informative results. In this measurement, the working set size was progressively increased while maintaining a fixed stride of 64 bytes. The objective was to observe latency increases corresponding to transitions between cache levels and eventually to main memory.

The x86-64 Linux platform demonstrates the clearest hierarchy among the three architectures. For working sets below roughly 30 KiB, measured latency remains near 1.3 to 1.9 ns. This region likely represents accesses that fit entirely within the processor's L1 data cache. Around 35 KiB, latency jumps from approximately 1.3 ns to over 3 ns. This increase corresponds closely to the operating system's reported L1 cache capacities, which range between 64 KiB and 96 KiB depending on the processor used. Although the exact transition point does not match the reported cache sizes perfectly, the increase strongly suggests movement into a slower cache level.

As working-set size continues growing, additional transitions become visible. Around several hundred kilobytes, latency rises into the range of 5 to 10 ns. Near one megabyte, latency reaches approximately 10 to 15 ns. Beyond approximately 10–20 MiB, latency grows dramatically and eventually exceeds 100 ns at the largest working-set sizes. These trends align with expectations for movement through L2 cache, L3 cache, and finally main memory.

The ARM64 Linux measurements display a different pattern. Low working-set sizes produce latencies below 2 ns, often below 1 ns. For much of the measurement range, latency remains remarkably stable compared with x86-64. Significant increases are not observed until very large working sets are reached. The automated analysis estimated a first knee near 28 MiB, substantially larger than the corresponding x86 estimate. This result may be related to the large cache capacities reported on the ARM systems, which include L2 caches as large as 12 MiB and shared L3 caches ranging from 96 MiB to 128 MiB. The relatively flat latency profile suggests that a large fraction of the tested working sets remained cache-resident throughout much of the experiment.

Apple Silicon presents the most difficult dataset to interpret. Small working-set measurements contain several reported values of 0.00 ns per access. These values are clearly impossible in physical hardware and result from timer-resolution limitations. Because the benchmark interval was shorter than the timing mechanism's resolution, observed durations rounded down to zero. Consequently, any automated analysis that relies on these small-size measurements becomes unreliable.

Despite this limitation, the Apple Silicon data does show several meaningful trends. Latency remains relatively low through working sets of several megabytes and begins increasing substantially beyond approximately 5 MiB. At larger sizes, latency rises rapidly, eventually exceeding 150 ns. These results are broadly consistent with the operating system's report of a 12 MiB L2 cache, although the data quality issues prevent precise conclusions.

### Comparison with Reported Cache Hierarchies

A major objective of the project was comparing experimentally observed behavior with cache hierarchy information reported by the operating system.

The x86-64 systems exhibited the greatest variability because multiple processor models were involved. The Intel Xeon system reported a 480 MiB L3 cache, while the AMD EPYC processors reported 32 MiB L3 caches. Such large differences naturally affect memory behavior. Since pooled medians combine results from several machines, the resulting latency curve represents an aggregate rather than a single hardware configuration. This complicates interpretation because observed transitions may reflect averaging across different cache hierarchies.

The ARM systems also introduced heterogeneity. Runs 1, 5, and 6 used Neoverse-V3 processors reporting 12 MiB L2 and 96 MiB L3 caches, while Runs 7 and 9 used Neoverse-N2 processors with 4 MiB L2 and 128 MiB L3 caches. Consequently, the pooled results merge data from systems with substantially different cache organizations.

Apple Silicon provided a more consistent platform because only two runs were available and both used the same architecture. However, the timer-resolution problems partially offset that advantage.

Overall, the reported cache information helps explain several features of the measured data. The large ARM caches are consistent with the relatively flat latency curve. The AMD and Intel cache differences likely contribute to the variability observed within x86 measurements. However, the experimental data rarely reveals cache boundaries with the precision suggested by hardware specifications. Real-world measurements are influenced by many factors beyond cache capacity alone.

### Variability and Measurement Reliability

One of the most important findings of this project is the degree of variability present in repeated measurements. Even within the same architecture category, substantial differences occurred between runs.

For x86-64 systems, latency values differed noticeably between Intel and AMD platforms. The summary statistics report a worst observed spread of approximately 6.8×. ARM64 measurements exhibited an even greater spread of approximately 17.3×. Such variability indicates that architectural differences, processor frequency behavior, virtualization overhead, and system load significantly influence results.

Apple Silicon displayed the smallest overall spread at approximately 2.3×. However, this apparent consistency must be interpreted cautiously because only two runs were available. A larger sample size could have revealed more variation.

Another important source of uncertainty comes from the benchmark's assumption of a fixed 3.0 GHz processor frequency. Modern processors employ aggressive dynamic frequency scaling, turbo boost technologies, and power-management mechanisms. Consequently, actual operating frequencies may differ substantially from 3.0 GHz during execution. Any conversion from nanoseconds to cycles therefore represents only an approximation.

### Limitations of the Experiment

Several limitations reduce the strength of the conclusions that can be drawn from the data.

First, all measurements were collected on a single day. The assignment requirement for measurements across multiple days was not satisfied. As a result, longer-term system variations could not be evaluated.

Second, multiple processor models were used within the same architecture group. Because cloud-hosted runners are allocated dynamically, successive runs may execute on different hardware. This makes direct comparison between runs more difficult and increases variability.

Third, the stride experiment began at 8 bytes rather than the assignment's specified starting value of 4 bytes. Although this difference may not dramatically alter conclusions, it represents a deviation from the intended methodology.

Fourth, Apple Silicon data contains several zero-latency measurements caused by timer-resolution limitations. These values distort summary statistics and reduce confidence in automated cache-boundary estimates.

Fifth, the cache-level experiment used a fixed 64-byte stride and a maximum working set of 256 MiB. On at least one system, the reported L3 cache size was 480 MiB, meaning the experiment never completely exceeded that cache capacity. Consequently, some memory hierarchy transitions may not have been fully observed.

Finally, the benchmark measures latency but does not directly measure cache hit rates, miss rates, or memory penalties. Therefore, quantities such as AMAT cannot be computed without introducing additional assumptions.

### Average Memory Access Time (AMAT) Considerations

The standard AMAT equation requires cache hit times, cache miss rates, and memory access penalties:

```text
AMAT = T_L1 + MR_L1 × (T_L2 + MR_L2 × (T_L3 + MR_L3 × T_memory))
```

The benchmark measures latency at different working-set sizes, but it does not directly measure cache hit rates or miss rates. A numerical AMAT therefore requires stated assumptions. The following calculation is illustrative and must not be interpreted as a directly measured AMAT.

For Run 9 on x86-64 Linux, the following measured working-set latencies are used as approximate proxies for the hierarchy levels. They are not isolated measurements of individual cache-hit penalties.

| Simplified model role | Run 9 working set | Measured latency proxy |
|---|---:|---:|
| L1-like | 29,103 bytes | 1.301762 ns |
| L2-like | 71,054 bytes | 3.718919 ns |
| L3-like | 2,524,354 bytes | 16.121416 ns |
| Memory-like (beyond L3) | 71,746,481 bytes | 122.685210 ns |

For this example, assume local hit rates of 95% at L1, 90% at L2, and 95% at L3. These are assumptions, not measured rates; the corresponding local miss rates are 5%, 10%, and 5%.

```text
AMAT = T_L1 + MR_L1 × (T_L2 + MR_L2 × (T_L3 + MR_L3 × T_memory))
AMAT = 1.301762 + 0.05 × (3.718919 + 0.10 × (16.121416 + 0.05 × 122.685210))
AMAT = 1.598986 ns ≈ 1.60 ns
```

**The estimated 1.60 ns is an illustrative, assumption-based result, not an experimentally measured AMAT.** The benchmark did not measure the assumed hit/miss rates, and the working-set latencies are proxies rather than isolated cache-level penalties. These assumptions limit the precision and generalizability of the result.

### Conclusion

This project successfully investigated memory hierarchy behavior on modern x86-64, ARM64, and Apple Silicon systems using repeated cache-line and cache-level measurements. The cache-level experiment revealed clear differences in latency behavior as working-set size increased, particularly on x86-64 systems where distinct transitions between memory hierarchy levels were visible. ARM64 systems demonstrated the benefits of large cache capacities, while Apple Silicon measurements suggested similar trends despite timer-resolution limitations.

At the same time, the results demonstrate the difficulty of inferring exact hardware characteristics from timing measurements alone. Cache-line sizes reported by the operating system could not be confidently identified through the stride experiment, and cache boundary estimates obtained from automated knee-detection algorithms should be viewed only as approximations. Variations in processor models, cloud-hosted execution environments, measurement precision, and benchmark assumptions all influenced the observed results.

Ultimately, the experiment confirms the fundamental importance of cache memory in modern computer performance. Access latency remained extremely low while data fit within cache structures and increased dramatically once accesses extended into larger cache levels or main memory. Although the exact cache boundaries were difficult to determine empirically, the overall trends strongly illustrate the core principle underlying memory hierarchy design: keeping frequently accessed data close to the processor is essential for achieving high performance.

## References

Bryant, Randal E., and David R. O'Hallaron. *Computer Systems: A Programmer's Perspective*. 3rd ed., Pearson, 2016. See Chapter 6, especially Sections 6.1–6.2 and 6.6.

Mississippi Valley State University, Department of Mathematics, Computer and Information Sciences. *CS 321 Course Project: Step-by-Step Guide — memprobe*. Fall 2026. Course handout.

Null, Linda, and Julia Lobur. *Essentials of Computer Organization and Architecture*. 6th ed., Jones & Bartlett Learning, 2023. See Chapter 6, especially Section 6.4.

Sattolo, Sandra. “An Algorithm to Generate a Random Cyclic Permutation.” *Information Processing Letters*, vol. 22, no. 6, 1986, pp. 315–317. https://doi.org/10.1016/0020-0190(86)90073-6.
