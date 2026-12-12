#include<iostream>
#include<vector>
#include<string>
using namespace std;

/*
Approach: Vertical Scanning
TC: O(s), s is total characters across all strings
SC: O(1)
*/

class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        if(strs.empty()) return "";
        for(int i=0;i<strs[0].size();i++) {
            char curr=strs[0][i];
            for(int j=1;j<strs.size();j++) {
                if(i==strs[j].size()||curr!=strs[j][i])
                    return strs[0].substr(0,i);
            }
        }
        return strs[0];
    }
};

int main() {
    Solution obj;
    vector<string> strs={"flower","flow","flight"};
    cout<<obj.longestCommonPrefix(strs);
    return 0;
}