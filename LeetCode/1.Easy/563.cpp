#include<cstdlib>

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
Approach: Recursion / DFS
TC: O(n)
SC: O(h), h is the height of tree
*/

class Solution {
    int dfs(TreeNode* node,int& sum) {
        if(!node) return 0;
        int L=dfs(node->left,sum);
        int R=dfs(node->right,sum);
        sum+=abs(L-R);
        return node->val+L+R;
    }
public:
    int findTilt(TreeNode* root) {
        int sum=0;
        dfs(root,sum);
        return sum;
    }
};