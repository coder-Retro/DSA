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
    int cams;
    int dfs(TreeNode* node) {
        
    }
public:
    int minCameraCover(TreeNode* root) {
        cams=0;
        if(dfs(root)==0) cams++;
        return cams;
    }
};