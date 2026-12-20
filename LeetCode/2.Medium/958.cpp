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
Approach: BFS / Queue
TC: O(n)
SC: O(w), w is the width of tree
*/

class Solution {
public:
    bool isCompleteTree(TreeNode* root) {
        if(!root) return true;
        queue<TreeNode*> q;
        q.push(root);
        bool seenNull=false;
        while(!q.empty()) {
            TreeNode* node=q.front();
            q.pop();
            if(!node) seenNull=true;
            else {
                if(seenNull) return false;
                q.push(node->left);
                q.push(node->right);
            }
        }
        return true;
    }
};