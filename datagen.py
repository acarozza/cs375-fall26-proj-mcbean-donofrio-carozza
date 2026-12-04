import os
import random

random.seed(42) # fixed seed so everyone gets the same files
N = 1_000_000 # requests per file
os.makedirs("data", exist_ok=True)

def save(name, reqs):
	with open(f"data/{name}.txt", "w") as f:
		f.write(f"{len(reqs)}\n")
		f.write("\n".join(map(str, reqs)) + "\n")
	print("wrote", name)

# Random: any block from 0 to 19,999
reqs = []
for x in range(N):
	reqs.append(random.randrange(20000))
save("random", reqs)

# Loop: 0, 1, 2, ..., 49,999, then repeat
reqs = []
for i in range(N):
	reqs.append(i % 50000)
save("loop", reqs)

# Hot set: blocks 0-99 are popular, pick one of them with probability p
for p in [50, 70, 90, 99]:
	reqs = []
	for _ in range(N):
		if random.random() < p / 100:
			reqs.append(random.randrange(100)) # popular block
		else:
			reqs.append(random.randrange(100, 100000)) # other block
	save(f"hot_{p}", reqs)
