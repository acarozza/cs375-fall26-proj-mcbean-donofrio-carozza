// LRU cache using a min-heap ordered by the time each block was last used
// The root of the heap is always the least recently used block
// A hash map tells us where each block is in the heap (or that it's not cached)
// Hit: update the block's timestamp, then sift it down --> O(log k)
// Miss: replace the root (the LRU block), then sift it down --> O(log k)
// Timestamps only ever increase, so an updated node can only move down

#include <unordered_map>
#include <vector>
using namespace std;

struct HeapNode {
	int block; // block stored in this node
	long long lastUsed; // time block was last used
};

// Move node i down until both children were used more recently than it
// Keeps posOf up to date for every node that moves
static void siftDown(vector<HeapNode>& heap, unordered_map<int, int>& posOf, int i) {
	int n = heap.size();
	while (true) {
		int left = 2 * i + 1;
		int right = 2 * i + 2;
		int smallest = i;
		if (left < n && heap[left].lastUsed < heap[smallest].lastUsed) {
			smallest = left;
		}
		if (right < n && heap[right].lastUsed < heap[smallest].lastUsed) {
			smallest = right;
		}
		if (smallest == i) {
			return; // heap property holds
		}
		swap(heap[i], heap[smallest]);
		posOf[heap[i].block] = i;
		posOf[heap[smallest].block] = smallest;
		i = smallest;
	}
}

int heapLRU(const vector<int>& reqs, int k) {
	vector<HeapNode> heap; // min-heap on lastUsed
	heap.reserve(k);
	unordered_map<int, int> posOf; // block --> index in heap
	int misses = 0;

	for (long long t = 0; t < (long long)reqs.size(); t++) {
		int b = reqs[t];

		auto it = posOf.find(b);
		if (it != posOf.end()) { // hit: it's now the most recently used
			int i = it->second;
			heap[i].lastUsed = t;
			siftDown(heap, posOf, i);
			continue;
		}

		misses++; // miss
		if ((int)heap.size() < k) {
			// cache not full: add at the end. t is the newest time, so it is
			// already >= its parent and no sift up is needed
			heap.push_back({b, t});
			posOf[b] = heap.size() - 1;
		}
		else { // cache full: evict the root (least recently used)
			posOf.erase(heap[0].block);
			heap[0] = {b, t};
			posOf[b] = 0;
			siftDown(heap, posOf, 0);
		}
	}
	return misses;
}
