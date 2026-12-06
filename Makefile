CXX = g++
# -O2 = compiler optimization. Needed for FAIR timing: without it, library-heavy
# code (unordered_map, heap, linked list) runs much slower than it should
# It does NOT change results - miss counts are same
CXXFLAGS = -O2 -std=c++17 -Wall

# NEED TO EDIT ONCE OTHER FILES ARE DONE
SRCS = driver.cpp array_lru.cpp heap_lru.cpp list_lru.cpp

driver: $(SRCS) loaddata.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o driver

data:
	python3 datagen.py

run: driver
	./driver

clean:
	rm -f driver
