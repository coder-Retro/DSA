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
Approach: Greedy / Recursion / DFS
TC: O(n)
SC: O(h), h is the height of tree
*/

class Solution {
    int cams;
    int dfs(TreeNode* node) {
        if(!node) return 2;
        int L=dfs(node->left);
        int R=dfs(node->right);
        if(L==0 || R==0) { cams++; return 1; }
        if(L==1 || R==1) return 2;
        return 0;
    }
public:
    int minCameraCover(TreeNode* root) {
        cams=0;
        if(dfs(root)==0) cams++;
        return cams;
    }
};