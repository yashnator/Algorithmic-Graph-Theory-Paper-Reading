import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

df = pd.read_csv("experiment_results.csv")
n = df["n"].to_numpy()
edges_H = df["edges_H"].to_numpy()
c = np.mean(edges_H / (n ** 1.5))
n_fit = np.linspace(min(n), max(n), 200)
edges_fit = c * (n_fit ** 1.5)

# ---- Plot 1: Edge growth ----
plt.figure(figsize=(12,5))

plt.subplot(1,2,1)
plt.plot(n, edges_H, 'o-', label="Measured |E_H|", linewidth=2)
plt.plot(n_fit, edges_fit, '--', label=f"~ {c:.2f} * n^(3/2)", linewidth=2)
plt.title("Edges in k-Spanner vs n")
plt.xlabel("n (nodes)")
plt.ylabel("|E_H|")
plt.legend()
plt.grid(True)

# ---- Plot 2: Time growth ----
plt.subplot(1,2,2)
plt.plot(n, df["time_ms"], 'o-', color='orange', label="Time (ms)")
plt.title("Computation Time vs n")
plt.xlabel("n (nodes)")
plt.ylabel("Time (ms)")
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.show()
