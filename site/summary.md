# Measurement summary

Pooled across every committed run. Latencies from shared
virtual machines: treat the spread as real uncertainty. The shaded
bands show the observed minimum-to-maximum range at each x-value.

**Timer-resolution note:** non-positive ns/access observations were
excluded from plotted summaries because a reported 0 ns is below
the effective timer resolution, not a physically possible zero-latency
access. The raw measurements remain unchanged in data/.

| architecture   |   runs |   fastest ns |   slowest ns |   ratio | first knee   | worst run-to-run spread   |
|:---------------|-------:|-------------:|-------------:|--------:|:-------------|:--------------------------|
| arm64-apple    |      2 |         0.72 |        158.5 |   219.8 | 4.7 MiB      | 2.3x                      |
| arm64-linux    |      7 |         1.19 |        134.4 |   112.6 | 55.5 KiB     | 20.6x                     |
| x86_64-linux   |      7 |         1.27 |        131   |   102.7 | 28.4 KiB     | 4.3x                      |
