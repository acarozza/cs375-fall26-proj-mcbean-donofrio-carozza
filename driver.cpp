// runs every LRU version on every dataset and cache size, times them,
// checks they agree (same number misses), and then saves the results in csv (results.csv)
// Run: ./driver (3 runs per test, averaged)
//	./driver (1 run per test, faster for quick checks)
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "loaddata.h"
using namespace std;

// Each LRU version - takes the requests and cache size k, returns # of misses
// Uncomment once file/implementations are done
int arrayLRU(const vector<int>& reqs, int k); // Ashley
// int heapLRU(const vector<int>& reqs, int k); // Chris
// int listLRU(const vector<int>& reqs, int k); // Andrew

struct Version {
	string name;
	int (*run)(const vector <int>&, int);
};

//Uncomment once files are added to Makefile
vector<Version> versions = {
	{"array", arrayLRU},
	// {"heap", heapLRU},
	// {"list", listLRU,
};

vector<string> datasets = {"random", "loop", "hot_50", "hot_70", "hot_90", "hot_99"};
vector<int> cacheSizes = {10, 100, 1000, 10000};

int main(int argc, char* argv[]) {
	int reps = 3;
    	if (argc > 1) reps = atoi(argv[1]);

    	FILE* out = fopen("results.csv", "w");
    	if (!out) { perror("results.csv"); return 1; }
    	fprintf(out, "dataset,k,version,misses,hit_rate,avg_ms\n");

    	bool allMatch = true;

    	for (const string& name : datasets) {
        	vector<int> reqs = loadRequests("data/" + name + ".txt");

        	for (int k : cacheSizes) {
            		int firstMisses = -1;

            		for (const Version& v : versions) {
                		int misses = 0;
                		double totalMs = 0;

                		for (int r = 0; r < reps; r++) {
                    			auto start = chrono::steady_clock::now();
                    			misses = v.run(reqs, k);
                    			auto end = chrono::steady_clock::now();
                    			totalMs += chrono::duration<double, milli>(end - start).count();
                		}
                		double avgMs = totalMs / reps;
                		double hitRate = 1.0 - (double)misses / reqs.size();

                		// All versions must agree on the number of misses
                		if (firstMisses == -1) {
                    			firstMisses = misses;
                		} else if (misses != firstMisses) {
                    			allMatch = false;
                    		printf("MISMATCH: %s got %d misses, expected %d\n", v.name.c_str(), misses, firstMisses);
                		}

				printf("%-7s k=%-6d %-6s misses=%-8d hit rate=%5.1f%%  %10.1f ms\n", name.c_str(), k, v.name.c_str(), misses, 100 * hitRate, avgMs);
                		fprintf(out, "%s,%d,%s,%d,%.4f,%.3f\n", name.c_str(), k, v.name.c_str(), misses, hitRate, avgMs);
                		fflush(out);
            		}
        	}
	}

    	fclose(out);
    	printf("\nResults saved to results.csv\n");
    	if (allMatch) {
        	printf("All versions agree on miss counts.\n");
        	return 0;
    	} else {
        	printf("WARNING: versions disagree on miss counts - check for bugs\n");
        	return 1;
    	}
}
