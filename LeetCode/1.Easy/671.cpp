#include<climits>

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
    void dfs(TreeNode* node,long& f,long& s) {
        if(!node) return;
        int curr=node->val;
        if(curr<f) { s=f; f=curr; }
        else if(curr>f && curr<s) s=curr;
        dfs(node->left,f,s);
        dfs(node->right,f,s);
    }
public:
    int findSecondMinimumValue(TreeNode* root) {
        long first=LONG_MAX,second=LONG_MAX;
        dfs(root,first,second);
        return (second==LONG_MAX?-1:second);
    }
};