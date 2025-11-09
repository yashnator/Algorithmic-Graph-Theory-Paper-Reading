import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("experiment_results.csv")
n = df["n"]
m = df["m"]

# Graph n vs m plots
plt.figure(figsize=(6, 4))
plt.plot(n, m, 'o-', linewidth=2, label="m (number of edges)")
plt.title("n vs m (Original Graph Size)")
plt.xlabel("n (number of nodes)")
plt.ylabel("m (number of edges)")
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.show()
