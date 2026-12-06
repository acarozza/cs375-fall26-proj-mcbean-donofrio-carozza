# Makes results graphs from driver's CSV output
# To use: python3 plot.py (reads results.csv)

import csv
import sys
import matplotlib
matplotlib.use("Agg") # save to files, no window needed (would crash otherwise)
import matplotlib.pyplot as plt

filename = "results.csv"
if len(sys.argv) > 1:
	filename = sys.argv[1]

# Read the CSV into a list of rows
rows = []
with open(filename) as f:
	for row in csv.DictReader(f):
		row["k"] = int(row["k"])
		row["hit_rate"] = float(row["hit_rate"])
		row["avg_ms"] = float(row["avg_ms"])
		rows.append(row)

# Find the version names (array, heap, list) in the order they appear
versions = []
for row in rows:
	if row["version"] not in versions:
		versions.append(row["version"])

# Helpers used to sort rows
def by_k(row):
	return row["k"]

def by_hit_rate(row):
	return row["hit_rate"]

# Graph 1: running time vs. cache size, one line per version
# Uses loop.txt (every request is a miss) so eviction cost is genuinely seen
plt.figure()
for v in versions:
	points = []
	for r in rows:
		if r["dataset"] == "loop" and r["version"] == v:
			points.append(r)
	points.sort(key=by_k)

	xs = []
	ys = []
	for r in points:
		xs.append(r["k"])
		ys.append(r["avg_ms"])
	plt.plot(xs, ys, marker="o", label=v)

plt.xscale("log")
plt.yscale("log")
plt.xlabel("Cache size k")
plt.ylabel("Running time (ms)")
plt.title("Running time vs. cache size (loop pattern, 0% hits)")
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig("graph_cache_size.png", dpi=150, bbox_inches="tight")
print("saved graph_cache_size.png")


# Graph 2: running time vs. hit rate at the largest cache size, one line per version.
biggest_k = 0
for r in rows:
	if r["k"] > biggest_k:
		biggest_k = r["k"]

plt.figure()
for v in versions:
	points = []
	for r in rows:
		if r["k"] == biggest_k and r["version"] == v:
			points.append(r)
	points.sort(key=by_hit_rate)

	xs = []
	ys = []
	for r in points:
		xs.append(100 * r["hit_rate"])
		ys.append(r["avg_ms"])
	plt.plot(xs, ys, marker="o", label=v)

plt.yscale("log")
plt.xlabel("Hit rate (%)")
plt.ylabel("Running time (ms)")
plt.title(f"Running time vs. hit rate (k = {biggest_k:,})")
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig("graph_hit_rate.png", dpi=150, bbox_inches="tight")
print("saved graph_hit_rate.png")
