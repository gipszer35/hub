#include <cassert>
#include <iostream>
#include <unordered_map>

using namespace std;

struct Node {
   int key;
   int value;
   Node *prev;
   Node *next;
   Node(int key, int value) : key(key), value(value), prev(nullptr), next(nullptr) {}
};

// Least Recently Used (LRU) Cache with O(1) time complexity for get and put
class LRUCache {
   int capacity;
   Node *head; // Dummy head sentinel (most recently used side)
   Node *tail; // Dummy tail sentinel (least recently used side)
   unordered_map<int, Node *> map;

   // Unlinks a node from the doubly linked list without freeing memory
   void unlinkFromList(Node *node) {
      Node *prev = node->prev;
      Node *next = node->next;
      prev->next = next;
      next->prev = prev;
   }

   // Inserts a node right after the dummy head. The last inserted is the most recently used
   void insertToList(Node *node) {
      Node *next = head->next;
      head->next = node;
      node->prev = head;
      next->prev = node;
      node->next = next;
   }

 public:
   explicit LRUCache(int capacity) : capacity(capacity) {
      head = new Node(-1, -1);
      tail = new Node(-1, -1);
      head->next = tail;
      tail->prev = head;
   }

   ~LRUCache() {
      Node *curr = head;
      while (curr) {
         Node *next = curr->next;
         delete curr;
         curr = next;
      }
   }

   // Prevent accidental shallow copies of raw pointers
   LRUCache(const LRUCache &) = delete;
   LRUCache &operator=(const LRUCache &) = delete;

   void put(int key, int value) {
      if (capacity <= 0) return;

      if (map.find(key) != map.end()) {
         Node *existing = map[key];
         existing->value = value;
         unlinkFromList(existing);
         insertToList(existing);
         return;
      }

      Node *node = new Node(key, value);
      map[key] = node;
      insertToList(node);

      if (static_cast<int>(map.size()) > capacity) {
         Node *lru = tail->prev;
         map.erase(lru->key);
         unlinkFromList(lru);
         delete lru;
      }
   }

   int get(int key) {
      if (map.find(key) != map.end()) {
         Node *node = map[key];
         unlinkFromList(node);
         insertToList(node);
         return node->value;
      }
      return -1;
   }
};

int main() {
   // Basic insertion, eviction, and updating existing keys
   LRUCache cache(3);
   cache.put(1, 10);
   cache.put(2, 20);
   cache.put(3, 30);
   cache.put(4, 40);

   assert(cache.get(1) == -1);
   assert(cache.get(4) == 40);

   cache.put(4, 42); // Updates value and refreshes recency
   assert(cache.get(4) == 42);
   assert(cache.get(7) == -1); // Non-existent key

   // Verify get() refreshes recency before eviction
   LRUCache recencyCache(2);
   recencyCache.put(1, 1);
   recencyCache.put(2, 2);
   assert(recencyCache.get(1) == 1); // Key 1 becomes MRU; key 2 becomes LRU
   recencyCache.put(3, 3);           // Evicts key 2, keeps key 1
   assert(recencyCache.get(2) == -1);
   assert(recencyCache.get(1) == 1);
   assert(recencyCache.get(3) == 3);

   // Zero-capacity edge case
   LRUCache emptyCache(0);
   emptyCache.put(1, 100);
   assert(emptyCache.get(1) == -1);

   cout << "All LRU Cache tests passed!" << endl;
   return 0;
}
