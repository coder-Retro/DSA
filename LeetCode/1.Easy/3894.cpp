#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Simulation
TC: O(1)
SC: O(1)
*/

class Solution {
public:
    string trafficSignal(int timer) {
        if(timer==0) return "Green";
        if(timer==30) return "Orange";
        if(30<timer && timer<=90) return "Red";
        return "Invalid";
    }
};

int main() {
    Solution obj;
    vector<int> tests={60,5};
    for(int test:tests) cout<<obj.trafficSignal(test)<<'\n';
    return 0;
}