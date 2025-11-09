
# Algorithmic Graph Theory — Paper Reading & Experiments (COL751)

This repository collects implementations, generated graphs, and plotting scripts used while reading and reproducing results from papers for the Algorithmic Graph Theory course (COL751).

## Contents

- `k-spanner.cpp` — C++ implementation used to build k-spanners (primary experiment code).
- `Data/` — datasets, generated graphs, results and experiment CSVs. Key subfolders:
	- `Graphs/` — generated graphs grouped by experiment (e.g. `2-spanner`, `6-spanner`, `6-spanner-dense`).
	- `experiment_results-*.csv` — CSV files with aggregated experiment outputs.
	- other helper text files used by experiments.
- `plotting_scripts/` — Python scripts used to process results and create figures:
	- `edge_growth.py` — plot edge growth / edges added over time.
	- `input_graph.py` — tools to read/convert input graphs.
	- `memory_usage.py` — scripts to analyze memory usage from runs.
- `figures/` — generated figures (organized per experiment type).

## Rrun experiments & plots

Build / run the C++ spanner program (simple example):

```bash
g++ -O2 -std=c++17 k-spanner.cpp -o k-spanner

./k-spanner Data/Graphs/2-spanner/graph_G_1000.txt
```

Run plotting scripts (examples):

```bash
python3 plotting_scripts/edge_growth.py Data/experiment_results-2-spanner.csv --out figures/2-spanner/edge_growth.png

python3 plotting_scripts/memory_usage.py Data/experiment_results-6-spanner.csv --out figures/6-spanner/memory.png
```

Adjust paths and filenames to match the files inside `Data/`.

## Papers / References

Add citation and short notes for each paper you read. Example format to add to this README or a separate `PAPERS.md`:

```
Additive spanners: A simple construction — Mathias Bæk Tejs Knudsen, 2014
- Determinisc k-spanner-completion for k = 2 and k = 6 having optimal memory usage
```
