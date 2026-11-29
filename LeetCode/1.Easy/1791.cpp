#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Common Node Check
TC: O(1)
SC: O(1)
*/

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        bool shared1=edges[0][0]==edges[1][0];
        bool shared2=edges[0][0]==edges[1][1];
        return shared1||shared2?edges[0][0]:edges[0][1];
    }
};

int main() {
    Solution obj;
    vector<vector<vector<int>>> edges={
        {
            {1,2},{2,3},{4,2}
        },{
            {1,2},{5,1},{1,3},{1,4}
        }
    };
    for(auto edge:edges) cout<<obj.findCenter(edge)<<'\n';
    return 0;
}