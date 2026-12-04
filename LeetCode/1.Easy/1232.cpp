#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Slope Matching
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    bool checkStraightLine(vector<vector<int>>& coordinates) {
        int dx=coordinates[1][0]-coordinates[0][0];
        int dy=coordinates[1][1]-coordinates[0][1];
        for(int i=2;i<coordinates.size();i++) {
            int dx1=coordinates[i][0]-coordinates[0][0];
            int dy1=coordinates[i][1]-coordinates[0][1];
            if(dx*dy1!=dy*dx1) return false;
        }
        return true;
    }
};

int main() {
    Solution obj;
    vector<vector<vector<int>>> tests={
        {{1,2},{2,3},{3,4},{4,5},{5,6},{6,7}},
        {{1,1},{2,2},{3,4},{4,5},{5,6},{7,7}}
    };
    for(auto test:tests) cout<<(obj.checkStraightLine(test)?"true":"false")<<'\n';
    return 0;
}