#include<vector>
#include<queue>
#include<climits>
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
    vector<int> largestValues(TreeNode* root) {
        if(!root) return {};
        vector<int> vals;
        queue<TreeNode*> q;
        q.push(root);
        while(!q.empty()) {
            int size=q.size();
            long largest=LONG_MIN;
            for(int i=0;i<size;i++) {
                TreeNode* node=q.front();
                q.pop();
                if(node->val>largest) largest=node->val;
                if(node->left) q.push(node->left);
                if(node->right) q.push(node->right);
            }
            vals.push_back(largest);
        }
        return vals;
    }
};