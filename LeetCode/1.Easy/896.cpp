#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Sorted Check
TC: O(n)
SC: O(1)
*/

class Solution {
    bool isAscending(const vector<int>& v) {
        for(int i=0;i<v.size()-1;i++) if(v[i]>v[i+1]) return false;
        return true;
    }
    bool isDecending(const vector<int>& v) {
        for(int i=0;i<v.size()-1;i++) if(v[i]<v[i+1]) return false;
        return true;
    }
public:
    bool isMonotonic(vector<int>& nums) {
        return isAscending(nums)||isDecending(nums);
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {1,2,2,3},
        {6,5,4,4},
        {1,3,2}
    };
    for(auto test:tests) cout<<(obj.isMonotonic(test)?"true":"false")<<'\n';
    return 0;
}