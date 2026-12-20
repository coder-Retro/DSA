#include<iostream>
#include<vector>
using namespace std;

void preOrder(vector<int> vals, int i) {
    if(i>=vals.size()) return;
    cout<<vals[i]<<" ";
    preOrder(vals,i*2+1);
    preOrder(vals,i*2+2);
}

void inOrder(vector<int> vals, int i) {
    if(i>=vals.size()) return;
    inOrder(vals,i*2+1);
    cout<<vals[i]<<" ";
    inOrder(vals,i*2+2);
}

void postOrder(vector<int> vals, int i) {
    if(i>=vals.size()) return;
    postOrder(vals,i*2+1);
    postOrder(vals,i*2+2);
    cout<<vals[i]<<" ";
}

void levelOrder(vector<int> vals, int i) {
    if(i>=vals.size()) return;
    cout<<vals[i]<<" ";
    levelOrder(vals,i+1);
}

int main() {
    vector<int> vals={1,2,3,4,5,6,7};
    preOrder(vals,0); cout<<"\n";
    inOrder(vals,0); cout<<"\n";
    postOrder(vals,0); cout<<"\n";
    levelOrder(vals,0);
    return 0;
}