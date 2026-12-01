#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Greedy / Max-tracking
TC: O(n)
SC: O(n)
*/

class Solution {
public:
    bool canJump(vector<int>& nums) {
        int reach=0;
        for(int i=0;i<(int)nums.size();i++)
            if(i>reach) return false;
            else reach=max(reach,i+nums[i]);
        return true;
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {2,3,1,1,4},
        {3,2,1,0,4}
    };
    for(auto test:tests) cout<<(obj.canJump(test)?"true":"false")<<'\n';
    return 0;
}