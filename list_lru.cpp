// LRU cache using a doubly linked list ordered by recency
// The front of the list is the most recently used block, the back is the least recently used
// A hash map tells us which list node holds each block (or that it's not cached)
// Hit: unlink the node and move it to the front --> O(1)
// Miss: reuse the node at the back (the LRU block) and move it to the front --> O(1)
// The list nodes are stored in a fixed vector (k nodes plus one sentinel) and linked
// by index, so the list itself never allocates memory while processing requests

#include <unordered_map>
#include <vector>
using namespace std;

struct ListNode {
	int block; // block stored in this node
	int prev; // index of the node before this one (more recently used)
	int next; // index of the node after this one (less recently used)
};

// Take node i out of the list
static void removeNode(vector<ListNode>& nodes, int i) {
	nodes[nodes[i].prev].next = nodes[i].next;
	nodes[nodes[i].next].prev = nodes[i].prev;
}

// Put node i at the front of the list (right after the sentinel)
static void pushFront(vector<ListNode>& nodes, int sentinel, int i) {
	int first = nodes[sentinel].next;
	nodes[i].prev = sentinel;
	nodes[i].next = first;
	nodes[first].prev = i;
	nodes[sentinel].next = i;
}

int listLRU(const vector<int>& reqs, int k) {
	// nodes[0..k-1] are cache slots, nodes[k] is the sentinel.
	// sentinel.next = most recently used, sentinel.prev = least recently used
	vector<ListNode> nodes(k + 1);
	int sentinel = k;
	nodes[sentinel].prev = sentinel;
	nodes[sentinel].next = sentinel;

	unordered_map<int, int> nodeOf; // block --> index of its node
	int used = 0; // how many slots are filled
	int misses = 0;

	for (long long t = 0; t < (long long)reqs.size(); t++) {
		int b = reqs[t];

		auto it = nodeOf.find(b);
		if (it != nodeOf.end()) { // hit: move to the front
			int i = it->second;
			removeNode(nodes, i);
			pushFront(nodes, sentinel, i);
			continue;
		}

		misses++; // miss
		int i;
		if (used < k) { // cache not full: use the next empty node
			i = used;
			used++;
		}
		else { // cache full: the node at the back is the LRU block
			i = nodes[sentinel].prev;
			nodeOf.erase(nodes[i].block); // evict the old block
			removeNode(nodes, i);
		}
		nodes[i].block = b;
		pushFront(nodes, sentinel, i);
		nodeOf[b] = i;
	}
	return misses;
}