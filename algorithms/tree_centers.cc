#include <iostream>
#include <utility>
#include <vector>
#include "graph.h"

/**
 * Finds the center vertex (or vertices) of an undirected tree.
 * Uses iterative leaf-peeling in O(V) time and space.
 *
 * @return A vector containing 1 or 2 center node indices.
 */
std::vector<int> treeCenters(const graph::UndirectedGraph &g) {
   const size_t n = g.numberOfNodes();
   if (n == 0)
      return {};

   std::vector<int> degree(n, 0);
   std::vector<int> leaves;

   for (size_t i = 0; i < n; ++i) {
      degree[i] = static_cast<int>(g[i].size());
      if (degree[i] <= 1) {
         leaves.push_back(static_cast<int>(i));
         degree[i] = 0;
      }
   }

   size_t count = leaves.size();
   std::vector<int> nextLeaves;

   // Peel leaf layers inward until only the center(s) remain
   while (count < n) {
      nextLeaves.clear();
      for (int node : leaves) {
         for (int neighbor : g[node]) {
            --degree[neighbor];
            if (degree[neighbor] == 1) {
               nextLeaves.push_back(neighbor);
            }
         }
         degree[node] = 0;
      }
      count += nextLeaves.size();
      leaves = std::move(nextLeaves);
   }

   return leaves;
}

int main() {
   graph::UndirectedGraph graph(10);
   graph.addEdge(0, 1);
   graph.addEdge(1, 4);
   graph.addEdge(1, 3);
   graph.addEdge(3, 2);
   graph.addEdge(3, 6);
   graph.addEdge(3, 7);
   graph.addEdge(6, 9);
   graph.addEdge(4, 8);
   graph.addEdge(4, 5);

   for (int center : treeCenters(graph)) {
      std::cout << center << '\n';
   }

   return 0;
}
