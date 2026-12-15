#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Floyd Cycle Detection
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int slow=0,fast=0;
        while(true) {
            slow=nums[slow];
            fast=nums[nums[fast]];
            if(slow==fast) break;
        }
        slow=0;
        while(slow!=fast) {
            slow=nums[slow];
            fast=nums[fast];
        }
        return slow;
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {1,3,4,2,2},
        {3,1,3,4,2},
        {3,3,3,3,3}
    };
    for(auto test:tests) cout<<obj.findDuplicate(test)<<'\n';
    return 0;
}