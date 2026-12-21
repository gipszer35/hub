#include <iostream>
#include <memory>
#include <queue>
#include <vector>

using namespace std;

vector<vector<int>> tree;

class TreeNode {
 public:
   TreeNode(int id, TreeNode *parent) : id(id), parent(parent) {}
   int id;
   TreeNode *parent;
   vector<unique_ptr<TreeNode>> children;
};

void addEdge(int a, int b) {
   tree[a].push_back(b);
   tree[b].push_back(a);
}

unique_ptr<TreeNode> rootTree(int node, TreeNode *parentNode) {
   unique_ptr<TreeNode> current = make_unique<TreeNode>(node, parentNode);

   for (int child : tree[node]) {
      if (parentNode == nullptr || child != parentNode->id) {
         unique_ptr<TreeNode> childPtr = rootTree(child, current.get());
         current->children.push_back(std::move(childPtr));
      }
   }
   return current;
}

void print_tree(TreeNode *root) {
   queue<pair<TreeNode *, int>> q;
   int level = 0;
   q.push({root, level});

   while (!q.empty()) {
      auto pair = q.front();
      q.pop();
      TreeNode *node = pair.first;
      if (level != pair.second) {
         cout << endl; // add a new line before the next level
         level = pair.second;
      }
      cout << "level=" << level << " id=" << node->id << endl;
      for (const auto &childPtr : node->children) {
         q.push({childPtr.get(), level + 1});
      }
   }
}

int main() {
   int n = 7;

   tree.resize(n);

   addEdge(0, 1);
   addEdge(0, 2);
   addEdge(1, 3);
   addEdge(1, 4);
   addEdge(2, 5);
   addEdge(2, 6);

   unique_ptr<TreeNode> root = rootTree(0, nullptr);
   print_tree(root.get());
}
