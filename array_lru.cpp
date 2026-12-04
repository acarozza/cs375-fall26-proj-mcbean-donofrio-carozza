// LRU cache using simple array of timestamps
// Each cache slot stores a block and time it was last used
// A hash map tells us which slot a block is in (or that it's not cached)
// Hit: update the slot's timestamp --> O(1)
// Miss: scan all k slots for the oldest one --> O(k)

#include <unordered_map>
#include <vector>
using namespace std;

int arrayLRU(const vector<int>& reqs, int k) {
	vector<int> blocks(k); // blocks[i] = block stored in slot i
	vector<long long> lastUsed(k); // lastUsed[i] = time slot i was last used
	unordered_map<int, int> slotOf; // block --> slot it's stored in
	int used = 0; // how many slots are filled
	int misses = 0;

	for (long long t = 0; t < (long long)reqs.size(); t++) {
		int b = reqs[t];

		if (slotOf.count(b)) { // hit: just update its timestamp
			lastUsed[slotOf[b]] = t;
			continue;
		}

		misses++; // miss
		int slot;
		if (used < k) { // cache not full: use the next empty slot
			slot = used;
			used++;
		}
		else { // cache full: find the least recently used slot
			slot = 0;
			for (int i = 1; i < k; i++) {
				if (lastUsed[i] < lastUsed[slot]) {
					slot = i;
				}
			}
			slotOf.erase(blocks[slot]); // evict the old block
		}
		blocks[slot] = b;
		lastUsed[slot] = t;
		slotOf[b] = slot;
	}
	return misses;
}
