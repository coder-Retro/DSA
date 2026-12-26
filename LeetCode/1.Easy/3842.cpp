#include<iostream>
#include<vector>
using namespace std;

/*
Approach: Simulation
TC: O(n)
SC: O(1)
*/

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool> status(101,false);
        for(int bulb:bulbs) status[bulb]=!status[bulb];
        vector<int> ans;
        for(int i=1;i<=100;i++) if(status[i]) ans.push_back(i);
        return ans;
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {10,30,20,10},
        {100,100}
    };
    for(auto test:tests) {
        vector<int> ans=obj.toggleLightBulbs(test);
        cout<<"[";
        for(int i=0;i<ans.size();i++) {
            if(i) cout<<",";
            cout<<ans[i];
        }
        cout<<"]\n";
    }
    return 0;
}