CS375 Project: LRU Cache Implementations
Team members: Andrew McBean, Christopher D'Onofrio, and Ashley Carozza

How to run:
1. Build:
      make
2. Run the experiments:
      ./driver
This runs all three LRU versions (array, heap, linked list) on every dataset in data/ at cache sizes 10, 100, 1000, and 10000. 
Each test runs 3 times and is averaged. Results are printed and saved to results.csv.
3. Make the graphs (requires matplotlib):
      python3 plot.py results.csv
This saves graph_cache_size.png and graph_hit_rate.png.

Reproducing our results:
The datasets used in our presentation are already in data/. 
To regenerate them (the seed is fixed, so the files come out identical!):
      python3 datagen.py
Our presentation results are in final_results.csv. 
Miss counts will match exactly, but timings will vary by machine.
