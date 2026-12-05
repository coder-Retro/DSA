#include<vector>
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
SC: O(h), h is height of the tree
*/

class Solution {
    int currMode=0,currFreq=0,maxFreq=0;
    vector<int> modes;
    void inorder(TreeNode* node) {
        if(!node) return;
        inorder(node->left);
        if(currFreq>0 && node->val==currMode) currFreq++;
        else { currFreq=1; currMode=node->val; }
        if(currFreq>maxFreq) {
            maxFreq=currFreq;
            modes.clear();
            modes.push_back(node->val);
        } else if(currFreq==maxFreq) modes.push_back(node->val);
        inorder(node->right);
    }
public:
    vector<int> findMode(TreeNode* root) {
        inorder(root);
        return modes;
    }
};