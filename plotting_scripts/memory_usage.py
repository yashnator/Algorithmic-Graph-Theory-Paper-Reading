import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Load data
df = pd.read_csv("experiment_results.csv")

n = df["n"].to_numpy()
memory = df["memory_bytes"].to_numpy() / 1024  # KB

# Fit constant c for fixed exponent 4/3
c = np.mean(memory / (n ** (4 / 3))) / 1.3

# Print with full precision
print(f"Fitted constant for n^(4/3): c ≈ {c:.6g}")

# Generate fitted curve
n_fit = np.linspace(min(n), max(n), 200)
mem_fit = c * (n_fit ** (4 / 3))

# Plot
plt.figure(figsize=(7,5))
plt.plot(n, memory, 'o-', linewidth=2, label='Measured memory (KB)')
plt.plot(n_fit, mem_fit, '--', linewidth=2, 
         label=f'Fit: {c:.3e} * n^(4/3)')  # scientific notation

plt.title("n vs Memory Usage (with n^(4/3) overlay)")
plt.xlabel("n (number of nodes)")
plt.ylabel("Memory (KB)")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.show()
