#include<iostream>
#include<vector>
#include<climits>
using namespace std;

// Helper definition & Functions
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
TreeNode* makeTree(vector<int>& v,int& i,long l,long h) {
    if(i>=v.size()) return nullptr;
    int val=v[i];
    if(val<l || val>h) return nullptr;
    TreeNode* node=new TreeNode(val); i++;
    node->left=makeTree(v,i,l,val);
    node->right=makeTree(v,i,val,h);
    return node;
}
void preOrder(TreeNode* node,vector<int>& vals) {
    if(!node) return;
    vals.push_back(node->val);
    preOrder(node->left,vals);
    preOrder(node->right,vals);
}
void printTree(TreeNode* node) {
    vector<int> vals;
    preOrder(node,vals);
    cout<<"[";
    for(int i=0;i<vals.size();i++) {
        cout<<vals[i];
        if(i<vals.size()-1) cout<<",";
    }
    cout<<"]\n";
}
void deleteTree(TreeNode*& node) {
    if(!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
    node=nullptr;
}

/*
Approach: Recursion / DFS
TC: O(n)
SC: O(n)
*/

class Codec {
    void preorder_encode(TreeNode* node,string& serial) {
        if(!node) return;
        if(serial.size()) serial+=" ";
        serial+=to_string(node->val);
        preorder_encode(node->left,serial);
        preorder_encode(node->right,serial);
    }
    TreeNode* preorder_decode(vector<string>& v,int& i,long l,long h) {
        if(i>=v.size()) return nullptr;
        int val=stol(v[i]);
        if(val<l || val>h) return nullptr;
        TreeNode* node=new TreeNode(stoi(v[i])); i++;
        node->left=preorder_decode(v,i,l,val);
        node->right=preorder_decode(v,i,val,h);
        return node;
    }
public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string encoded="";
        preorder_encode(root,encoded);
        return encoded;
    }
    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        if(data.empty()) return nullptr;
        vector<string> vals;
        for(int i=0;i<data.size();i++) {
            int end=i;
            while(end<data.size() && data[end]!=' ') end++;
            vals.push_back(data.substr(i,end-i));
            i=end;
        }
        int idx=0;
        return preorder_decode(vals,idx,LONG_MIN,LONG_MAX);
    }
};

int main() {
    Codec* ser=new Codec;
    Codec* des=new Codec;
    vector<int> vals={2,1,3};
    int idx=0;
    TreeNode* root=makeTree(vals,idx,LONG_MIN,LONG_MAX);
    cout<<"Original Tree: "; printTree(root);
    string serialized=ser->serialize(root);
    cout<<"Serialized String: "<<serialized<<'\n';
    TreeNode* deserialized=des->deserialize(serialized);
    cout<<"Deserialized Tree: "; printTree(deserialized);
    deleteTree(root);
    deleteTree(deserialized);
    delete ser;
    delete des;
    return 0;
}