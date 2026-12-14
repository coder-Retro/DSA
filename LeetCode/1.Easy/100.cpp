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
TC: O(min(m,n)), m and n are number of node in p and q
SC: O(min(m,n)), m and n are number of node in p and q
*/

class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        queue<pair<TreeNode*,TreeNode*>> qu;
        qu.push({p,q});
        while(!qu.empty()) {
            auto [pN,qN] = qu.front(); qu.pop();
            if (!pN && !qN) continue;
            if (!pN || !qN || pN->val != qN->val) return false;
            qu.push({pN->left,qN->left});
            qu.push({pN->right,qN->right});
        }
        return true;
    }
};