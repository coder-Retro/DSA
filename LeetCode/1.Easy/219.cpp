#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

/*
Approach: Hashing
TC: O(n)
SC: O(n)
*/

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int,int> last;
        for(int i=0;i<nums.size();i++) {
            auto it=last.find(nums[i]);
            if(it!=last.end() && i-it->second<=k) return true;
            last[nums[i]]=i;
        }
        return false;
    }
};

int main() {
    Solution obj;
    vector<vector<int>> test_nums={
        {1,2,3,1},
        {1,0,1,1},
        {1,2,3,1,2,3}
    };
    vector<int> test_k={3,1,2};
    for(int i=0;i<test_k.size();i++)
        cout<<(obj.containsNearbyDuplicate(test_nums[i],test_k[i])?"true":"false")<<'\n';
    return 0;
}