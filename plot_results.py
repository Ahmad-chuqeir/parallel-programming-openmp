import csv
from pathlib import Path
import matplotlib.pyplot as plt

root = Path(__file__).resolve().parent
with (root / 'results.csv').open() as f:
    rows = list(csv.DictReader(f))
for metric, ylabel, filename in [('speedup', 'Speedup relative to baseline', 'speedup.png'), ('seconds', 'Median runtime (seconds)', 'runtime.png')]:
    fig, ax = plt.subplots(figsize=(8, 4.6))
    for kernel in ('SAXPY', 'MinMax', 'GaussSeidel'):
        data = [r for r in rows if r['kernel'] == kernel]
        ax.plot(range(len(data)), [float(r[metric]) for r in data], marker='o', label=kernel)
    ax.set_xticks(range(4), ['Baseline', '1 thread', '2 threads', '4 threads'])
    ax.set_ylabel(ylabel)
    ax.set_title('OpenMP performance comparison')
    if metric == 'seconds': ax.set_yscale('log')
    else: ax.axhline(1, linestyle='--', color='gray', linewidth=1)
    ax.legend()
    ax.grid(alpha=.25)
    fig.tight_layout()
    fig.savefig(root / filename, dpi=160)
    plt.close(fig)
