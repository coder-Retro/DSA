#include<iostream>
#include<vector>
#include<string>
using namespace std;

/*
Approach: Linear Pass / Case Conversion
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    string toLowerCase(string s) {
        for(char& ch:s) ch=tolower(ch);
        return s;
    }
};

int main() {
    Solution obj;
    vector<string> tests={
        "Hello",
        "here",
        "LOVELY"
    };
    for(string test:tests) cout<<obj.toLowerCase(test)<<'\n';
    return 0;
}