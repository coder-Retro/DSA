#include<iostream>
#include<vector>
#include<utility>
using namespace std;

// Helper Definitions & Functions
int firstBad=0;
bool isBadVersion(int version) { return version>=firstBad; }

/*
Approach: Binary Search
TC: O(log n)
SC: O(1)
*/

class Solution {
public:
    int firstBadVersion(int n) {
        int lo=1,hi=n;
        while(lo<hi) {
            int mid=lo+(hi-lo)/2;
            if(isBadVersion(mid)) hi=mid;
            else lo=mid+1;
        }
        return lo;
    }
};

int main() {
    Solution obj;
    vector<pair<int,int>> tests={{5,4},{1,1},{5,1},{5,5},{2147483647,2147483647}};
    for(auto& [n,bad]:tests) {
        firstBad=bad;
        cout<<obj.firstBadVersion(n)<<'\n';
    }
    return 0;
}