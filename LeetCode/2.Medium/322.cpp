#include<iostream>
#include<vector>
#include<climits>
#include<algorithm>
using namespace std;

/*
Approach: Dynamic Programming / Tabulation (bottom-up)
TC: O(s * n), s and n are amount and number of coins
SC: O(s), s = amount
*/

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount+1,INT_MAX);
        dp[0]=0;
        for(int i=1;i<=amount;i++) {
            for(int coin:coins) {
                if(i-coin>=0 && dp[i-coin]!=INT_MAX)
                    dp[i]=min(dp[i],1+dp[i-coin]);
            }
        }
        return dp[amount]>amount?-1:dp[amount];
    }
};

int main() {
    Solution obj;
    vector<vector<int>> tests={
        {1,2,5},
        {2},
        {1}
    };
    vector<int> amounts={11,3,0};
    for(int i=0;i<tests.size();i++)
        cout<<obj.coinChange(tests[i],amounts[i])<<'\n';
    return 0;
}