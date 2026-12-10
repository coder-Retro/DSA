#include<algorithm>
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
Approach: Recursion / DFS
TC: O(n)
SC: O(h), h is the height of tree
*/

class Solution {
    int height(TreeNode* node) {
        if(!node) return 0;
        int L=height(node->left);
        int R=height(node->right);
        return 1+max(L,R);
    }
public:
    int diameterOfBinaryTree(TreeNode* root) {
        if(!root) return 0;
        int curr=height(root->left)+height(root->right);
        int L=diameterOfBinaryTree(root->left);
        int R=diameterOfBinaryTree(root->right);
        return max(curr,max(L,R));
    }
};