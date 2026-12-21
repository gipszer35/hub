#include "graph.h"
#include <climits>
#include <iostream>
#include <queue>
#include <spdlog/spdlog.h>
#include <vector>

using namespace std;

struct NodeDistance {
   int vertex;
   int distance;

   // Sort in ascending order so the smallest distance comes first.
   bool operator>(const NodeDistance &other) const {
      return distance > other.distance;
   }
};

/* Runs Dijkstra's algorithm on the given
   graph, starting from the source vertex. */
vector<int> dijkstra(const graph::DirectedWeightedGraph &graph, int start) {
   size_t n = graph.numberOfNodes();
   vector<int> distances(n, INT_MAX);
   vector<bool> visited(n, false);
   priority_queue<NodeDistance, vector<NodeDistance>, greater<NodeDistance>> pq;
   distances[start] = 0;
   pq.push({start, 0});

   while (!pq.empty()) {
      const auto [vertex, distance] = pq.top();
      pq.pop();
      spdlog::debug("Pop (vertex, distance) from priority queue: ({},{})",
                    vertex, distance);
      visited[vertex] = true;
      for (graph::WeightedEdge edge : graph[vertex]) {
         spdlog::debug("Processing edge ({},{}) with weight {}",
                       vertex, edge.to, edge.weight);

         if (visited[edge.to]) {
            spdlog::debug("Vertex {} already visited. Skip", edge.to);
            continue;
         }
         int newDistance = distance + edge.weight;
         if (newDistance < distances[edge.to]) {
            distances[edge.to] = newDistance;
            pq.push(NodeDistance{edge.to, newDistance});
            spdlog::debug("Insert (vertex, distance) to priority queue: ({},{})",
                          edge.to, newDistance);
         }
      }
   }

   return distances;
}

void debugGraph(graph::DirectedWeightedGraph &graph) {
   // log graph edges.
   for (size_t vertex = 0; vertex < graph.numberOfNodes(); vertex++) {
      spdlog::debug("from edge {} to", vertex);
      for (graph::WeightedEdge edge : graph[vertex]) {
         spdlog::debug("({}, {}) -> {}", vertex, edge.to, edge.weight);
      }
   }
}

void printDistances(std::vector<int> &distances) {
   for (size_t vertex = 0; vertex < distances.size(); vertex++) {
      spdlog::info("distance to {} vertex is {}.", vertex, distances[vertex]);
   }
}

int main() {
   spdlog::set_level(spdlog::level::debug);
   graph::DirectedWeightedGraph graph(10);
   /*
   digraph G {
      rankdir=LR;
      node [shape=circle];
      0 -> 1 [label="10"];
      0 -> 2 [label="2"];
      1 -> 3 [label="1"];
      1 -> 4 [label="5"];
      2 -> 1 [label="2"];
      3 -> 2 [label="1"];
      3 -> 4 [label="1"];
      3 -> 6 [label="4"];
      4 -> 5 [label="2"];
      4 -> 8 [label="4"];
      5 -> 6 [label="1"];
      6 -> 7 [label="2"];
      7 -> 9 [label="2"];
      8 -> 7 [label="3"];
      8 -> 9 [label="4"];
   }
   */
   graph.addEdge(0, 1, 10);
   graph.addEdge(0, 2, 2);
   graph.addEdge(1, 3, 1);
   graph.addEdge(1, 4, 5);
   graph.addEdge(2, 1, 2);
   graph.addEdge(3, 2, 1);
   graph.addEdge(3, 4, 1);
   graph.addEdge(3, 6, 4);
   graph.addEdge(4, 5, 2);
   graph.addEdge(4, 8, 4);
   graph.addEdge(5, 6, 1);
   graph.addEdge(6, 7, 2);
   graph.addEdge(7, 9, 2);
   graph.addEdge(8, 7, 3);
   graph.addEdge(8, 9, 4);
   debugGraph(graph);

   // Expected distances from node 0: {0, 4, 2, 5, 6, 8, 9, 11, 10, 13}
   vector<int> distances = dijkstra(graph, 0);
   printDistances(distances);

   return 0;
}
