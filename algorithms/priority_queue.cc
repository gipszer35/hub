#include <spdlog/spdlog.h>
#include <vector>

using namespace std;

// A priority queue implementation based on a binary heap
// using a vector (array) as its underlying storage.
template <typename T>
class PriorityQueue {
   vector<T> heap; 
public:
   PriorityQueue(){};
   bool isEmpty(){
      heap.empty();
   }

   bool size(){
      heap.size();
   }
};


int main() {
   spdlog::set_level(spdlog::level::debug);
   spdlog::info("Testing priority queue.");
   PriorityQueue<int> pq;
   return 0;
}
