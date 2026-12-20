#include<iostream>
#include<vector>
using namespace std;

/*
Approach: 
TC: O(m*n)
SC: O(m*n)
*/

class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        int m=mat.size(),n=mat[0].size();
        vector<int> vals;
        int i=0,j=0;
        while(i<m && j<n) {
            vals.push_back(mat[i][j]);
            int sum=i+j;
            if(sum%2==0) {
                if(i && j<n-1) i--,j++;
                else if(j<n-1) j++;
                else i++;
            } else {
                if(j && i<m-1) i++,j--;
                else if(i<m-1) i++;
                else j++;
            }
        }
        return vals;
    }
};

int main() {
    Solution obj;
    vector<vector<vector<int>>> mats={
        {{1,2,3},{4,5,6},{7,8,9}},
        {{1,2},{3,4}}
    };
    vector<vector<int>> orders;
    for(auto& mat:mats) orders.push_back(obj.findDiagonalOrder(mat));
    for(auto& order:orders) {
        cout<<"[";
        for(int i=0;i<order.size();i++) {
            if(i) cout<<",";
            cout<<order[i];
        }
        cout<<"]\n";
    }
    return 0;
}