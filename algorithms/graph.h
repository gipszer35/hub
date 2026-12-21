#include <iostream>
#include <utility>
#include <vector>

namespace graph {

struct WeightedEdge {
   int to;
   int weight;
};

template <typename T>
class Graph {
   // Abstract base class representing a graph
 protected:
   std::vector<std::vector<T>> adj_;
   // Constructs a graph with n nodes.
   explicit Graph(size_t n) : adj_(n) {}

 public:
   virtual ~Graph() = default;

   size_t numberOfNodes() const noexcept {
      return adj_.size();
   }

   const std::vector<T> &operator[](size_t index) const {
      return adj_[index];
   }
};

class DirectedGraph : public Graph<int> {
 public:
   explicit DirectedGraph(size_t n) : Graph(n) {}

   void addEdge(int a, int b) {
      adj_[a].emplace_back(b);
   }
};

class UndirectedGraph : public Graph<int> {
 public:
   explicit UndirectedGraph(size_t n) : Graph(n) {}

   void addEdge(int a, int b) {
      adj_[a].emplace_back(b);
      adj_[b].emplace_back(a);
   }
};

class DirectedWeightedGraph : public Graph<WeightedEdge> {
 public:
   explicit DirectedWeightedGraph(size_t n) : Graph(n) {}

   void addEdge(int a, int b, int weight) {
      adj_[a].emplace_back(WeightedEdge{b, weight});
   }
};

class UndirectedWeightedGraph : public Graph<WeightedEdge> {
 public:
   explicit UndirectedWeightedGraph(size_t n) : Graph(n) {}

   void addEdge(int a, int b, int weight) {
      adj_[a].emplace_back(WeightedEdge{b, weight});
      adj_[b].emplace_back(WeightedEdge{a, weight});
   }
};

} // end namespace graph
