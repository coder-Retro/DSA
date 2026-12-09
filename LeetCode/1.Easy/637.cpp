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
Approach: BFS / Queue
TC: O(n)
SC: O(w), w is the width of tree
*/

class Solution {
public:
    vector<double> averageOfLevels(TreeNode* root) {
        if(!root) return {};
        vector<double> avgs;
        queue<TreeNode*> q;
        q.push(root);
        while(!q.empty()) {
            int size=q.size();
            long avg=0;
            for(int i=0;i<size;i++) {
                TreeNode* node=q.front();
                q.pop();
                avg+=node->val;
                if(node->left) q.push(node->left);
                if(node->right) q.push(node->right);
            }
            avgs.push_back(avg/double(size));
        }
        return avgs;
    }
};