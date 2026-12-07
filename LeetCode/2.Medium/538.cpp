#include<vector>
#include<queue>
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
Approach: DFS / Recursion / Reverse InOrder Traversal
TC: O(n)
SC: O(h), h is the height of tree
*/

class Solution {
    int total;
    void dfs(TreeNode* node) {
        if(!node) return;
        dfs(node->right);
        total+=node->val;
        node->val=total;
        dfs(node->left);
    }
public:
    TreeNode* convertBST(TreeNode* root) {
        total=0;
        dfs(root);
        return root;
    }
};