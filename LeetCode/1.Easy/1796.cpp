#include<iostream>
#include<vector>
#include<string>
#include<cctype>
using namespace std;

/*
Approach: Simulation / Linear Pass
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    int secondHighest(string s) {
        int first=-1,second=-1;
        for(char ch:s) {
            if(!isdigit(ch)) continue;
            int digit=ch-'0';
            if(digit==first || digit==second) continue;
            if(digit>first) second=first,first=digit;
            else if(digit>second) second=digit;
        }
        return second;
    }
};

int main() {
    Solution obj;
    vector<string> tests={"dfa12321afd","abc1111"};
    for(string test:tests) cout<<obj.secondHighest(test)<<'\n';
    return 0;
}