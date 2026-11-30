# Parallel Programming with C and OpenMP

An educational portfolio project based on parallel systems coursework at HTW Dresden (SAXPY, min/max reduction and 2D Gauss–Seidel iteration). This is a reconstructed, AI-assisted implementation of the concepts, not a verbatim copy of the original university submission.

## Experiments

- **SAXPY:** compute `y[i] = 2*x[i] + y[i]` using independent loop iterations.
- **Min/max:** combine thread-local extrema using OpenMP `reduction(min:...)` and `reduction(max:...)`.
- **Gauss–Seidel:** update a 2D grid in place. Tiles on the same anti-diagonal can run concurrently; barriers between diagonals preserve dependencies. The reference uses row-major traversal. This demonstration uses a fixed 100 sweeps on a 600 × 600 grid, rather than the convergence criterion of the original coursework.

## Build and run

Requires GCC with OpenMP (e.g. on Linux or WSL) and optionally Python 3 with Matplotlib for charts.

```bash
gcc -std=c11 -O2 -Wall -Wextra -fopenmp benchmark.c -o benchmark
./benchmark > results.csv
python -m pip install -r requirements.txt
python plot_results.py
```

The benchmark checks every SAXPY element, both extrema, and the complete Gauss–Seidel grid against its sequential reference. A nonzero exit status indicates an error. It checks that the requested OpenMP team size is available. The included run passed all checks.

## Results

Five repetitions per kernel and configuration; median elapsed time measured with `omp_get_wtime()`. SAXPY and min/max use 2,000,000 elements. Initialization and result checks are outside the timed regions. The CSV uses `threads=0` for the baseline: SAXPY and min/max run in serialized OpenMP regions; Gauss–Seidel uses a separate sequential loop. Other rows use 1, 2 or 4 OpenMP threads.

Speedup = baseline time / measured time. Efficiency = speedup / thread count (baseline convention: 1). The Gauss–Seidel baseline and parallel versions differ in traversal order and locality, so speedup includes these effects, not only threading. Apparent efficiency above 1 is possible and is not evidence of more than 100% hardware utilization.

| Kernel | Baseline (s) | 4 threads (s) | Speedup |
|---|---:|---:|---:|
| SAXPY | 0.001048 | 0.000851 | 1.23× |
| Min/max | 0.001115 | 0.000439 | 2.54× |
| Gauss–Seidel | 0.117321 | 0.036019 | 3.26× |

These are newly generated example measurements in a Linux container (GCC 14.2, CPU quota equivalent to 4 cores), not the original university lab results. Small timings are sensitive to noise, caches and hardware. Reproduce locally before discussing results in an interview.

![Runtime comparison](runtime.png)

![Speedup comparison](speedup.png)

## Files

- `benchmark.c`: three kernels, benchmark and correctness checks
- `results.csv`: measured runtimes, speedups and efficiencies
- `plot_results.py`: regenerate plots from the CSV
- `runtime.png`, `speedup.png`: performance charts
- `requirements.txt`: plotting dependency

## Project status

Coursework-inspired reconstruction with additional benchmarking and visualization. Review the code and verify course publication rules before uploading publicly.
