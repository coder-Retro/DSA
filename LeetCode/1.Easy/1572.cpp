#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Diagonal Formulae
TC: O(n);
SC: O(1)
*/

class Solution {
public:
    int diagonalSum(vector<vector<int>>& mat) {
        int m=mat.size();
        int sum=0;
        for(int i=0;i<m;i++) sum+=(mat[i][i]+mat[i][m-1-i]);
        if(m%2) sum-=(mat[m/2][m/2]);
        return sum;
    }
};

int main() {
    Solution obj;
    vector<vector<vector<int>>> tests={
        {{1,2,3},{4,5,6},{7,8,9}},
        {{1,1,1,1},{1,1,1,1},{1,1,1,1},{1,1,1,1}}
    };
    for(auto test:tests) cout<<obj.diagonalSum(test)<<'\n';
    return 0;
}