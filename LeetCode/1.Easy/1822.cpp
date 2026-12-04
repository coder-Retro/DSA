#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Linear Search
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    int arraySign(vector<int>& nums) {
        if(nums[0]==0) return 0;
        int sign;
        if(nums[0]<0) sign=-1;
        else sign=1;
        for(int i=1;i<nums.size();i++) {
            if(nums[i]==0) return 0;
            if(nums[i]<0) {
                if(sign==-1) sign=1;
                else sign=-1;
            }
        }
        return sign;
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {-1,-2,-3,-4,3,2,1},
        {1,5,0,2,-3},
        {-1,1,-1,1,-1}
    };
    for(auto test:tests) cout<<obj.arraySign(test)<<'\n';
    return 0;
}