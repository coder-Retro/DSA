#include<vector>
#include<queue>
#include<unordered_set>
#include<unordered_map>
using namespace std;

// Helper definition & Functions
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

/*
Approach: Queue / BFS
TC: O(n)
SC: O(w), w is the width of tree
*/

class Solution {
    // Make Undirected Graph from Tree
    unordered_map<int,vector<int>> undirectedGraph(TreeNode* root) {
        unordered_map<int,vector<int>> graph;
        queue<TreeNode*> q;q.push(root);
        while(!q.empty()) {
            TreeNode* node=q.front(); q.pop();
            for(TreeNode* child:{node->left,node->right}) {
                if(!child) continue;
                graph[node->val].push_back(child->val);
                graph[child->val].push_back(node->val);
                q.push(child);
            }
        }
        return graph;
    }
    // Perform BFS from Source
    int bfs(unordered_map<int,vector<int>>& graph,int source) {
        queue<int> q;
        q.push(source);
        unordered_set<int> visited;
        visited.insert(source);
        int minutes=-1;
        while(!q.empty()) {
            int size=q.size();
            minutes++;
            for(int i=0;i<size;i++) {
                int node=q.front();
                q.pop();
                for(int nb:graph[node]) {
                    if(!visited.contains(nb)) {
                        visited.insert(nb);
                        q.push(nb);
                    }
                }
            }
        }
        return minutes;
    }
public:
    int amountOfTime(TreeNode* root, int start) {
        unordered_map<int,vector<int>> graph=undirectedGraph(root);
        return bfs(graph,start);
    }
};