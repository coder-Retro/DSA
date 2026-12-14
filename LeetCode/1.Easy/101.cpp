#include<queue>
#include<utility>
using namespace std;

// Helper Definition & Functions
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

/*
Approach: BFS / Queue
TC: O(n)
SC: O(w), w is the width of tree
*/

class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        if(!root) return true;
        queue<pair<TreeNode*,TreeNode*>> q;
        q.push({root->left,root->right});
        while(!q.empty()) {
            auto [a,b] = q.front(); q.pop();
            if (!a && !b) continue;
            if (!a || !b || a->val != b->val) return false;
            q.push({a->left,b->right});
            q.push({a->right,b->left});
        }
        return true;
    }
};