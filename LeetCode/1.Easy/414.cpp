#include<iostream>
#include<vector>
#include<climits>
using namespace std;

/*
Approach: Three Rolling Variables 
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    int thirdMax(vector<int>& nums) {
        long int first,second,third;
        first=second=third=LONG_MIN;
        for(int num:nums) {
            if(num==first||num==second||num==third) continue;
            if(num>first) {
                third=second;
                second=first;
                first=num;
            } else if(num>second) {
                third=second;
                second=num;
            } else if(num>third) {
                third=num;
            }
        }
        return third==LONG_MIN?first:third;
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {3, 2, 1},
        {1, 2},
        {2, 2, 3, 1}
    };
    for(auto test:tests) cout<<obj.thirdMax(test)<<'\n';
    return 0;
}