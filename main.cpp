
#include <iostream>
#include <vector>
#include <unordered_map>
#include <sstream>

using namespace std;

// Structure to store node information
struct NodeInfo {
    int depth;
    int parent;
    NodeInfo(int d = -1, int p = -1) : depth(d), parent(p) {}
};

class Solution {
private:
    vector<int> tree;  // Store the tree in array form
    unordered_map<int, NodeInfo> nodeMap;  // Map node value to its depth and parent
    int index;  // Current index in the preorder traversal

    // Build the tree from preorder traversal and record depth and parent information
    void buildTree(int parent, int depth) {
        if (index >= tree.size() || tree[index] == -1) {
            index++;
            return;
        }
        
        int val = tree[index++];
        nodeMap[val] = NodeInfo(depth, parent);
        
        // Recursively build left and right subtrees
        buildTree(val, depth + 1);
        buildTree(val, depth + 1);
    }

public:
    Solution(const vector<int>& preorder) : tree(preorder), index(0) {
        buildTree(-1, 0);
    }
    
    // Check if two nodes are cousins (same depth, different parents)
    bool areCousins(int x, int y) {
        auto it_x = nodeMap.find(x);
        auto it_y = nodeMap.find(y);
        
        // If either node doesn't exist, return false
        if (it_x == nodeMap.end() || it_y == nodeMap.end()) {
            return false;
        }
        
        // Check if they have the same depth but different parents
        return (it_x->second.depth == it_y->second.depth) && 
               (it_x->second.parent != it_y->second.parent);
    }
};

int main() {
    int q;
    cin >> q;
    
    // Read the queries
    vector<pair<int, int>> queries(q);
    for (int i = 0; i < q; i++) {
        cin >> queries[i].first >> queries[i].second;
    }
    
    // Read the preorder traversal
    vector<int> preorder;
    int val;
    while (cin >> val) {
        preorder.push_back(val);
    }
    
    // Create solution object and process queries
    Solution sol(preorder);
    for (int i = 0; i < q; i++) {
        cout << (sol.areCousins(queries[i].first, queries[i].second) ? 1 : 0) << endl;
    }
    
    return 0;
}
