// requests.h - shared helper: load a request file made by testsetgen.py
// Usage: #include "requests.h"
// vector<int> reqs = loadRequests("data/random.txt");
#ifndef LOADDATA_H
#define LOADDATA_H

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

inline std::vector<int> loadRequests(const std::string& path) {
	FILE* f = fopen(path.c_str(), "r");
    	if (!f) { perror(path.c_str()); exit(1); }
    	size_t n;
    	if (fscanf(f, "%zu", &n) != 1) { fprintf(stderr, "bad file: %s\n", path.c_str()); exit(1); }
    	std::vector<int> reqs(n);
    	for (size_t i = 0; i < n; i++) {
        	if (fscanf(f, "%d", &reqs[i]) != 1) { fprintf(stderr, "short file: %s\n", path.c_str()); exit(1); }
    	}
    	fclose(f);
    	return reqs;
}

#endif
