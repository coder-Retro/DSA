#include<iostream>
#include<vector>
#include<queue>
#include<unordered_map>
#include<unordered_set>
using namespace std;

/*
Approach: Kahn's Algo / Topological Sort
TC: O(n²+E*n)
SC: O(n²)
*/

class Solution {

public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        vector<vector<int>> graph(numCourses);
        vector<int> in_degree(numCourses,0);
        for(auto& e:prerequisites) {
            graph[e[0]].push_back(e[1]);
            in_degree[e[1]]++;
        }
        queue<int> q;
        for(int i=0;i<numCourses;i++) if(in_degree[i]==0) q.push(i);
        unordered_map<int,unordered_set<int>> mp;
        while(!q.empty()) {
            int curr=q.front();
            q.pop();
            for(int next:graph[curr]) {
                mp[next].insert(curr);
                for(int pre:mp[curr]) {
                    mp[next].insert(pre);
                }
                if(--in_degree[next]==0) q.push(next);
            }
        }
        vector<bool> ans;
        for(auto& query:queries) {
            if(mp[query[1]].contains(query[0])) ans.push_back(true);
            else ans.push_back(false);
        }
        return ans;
    }
};

int main() {
    Solution obj;
    vector<int> num={2,2,3};
    vector<vector<vector<int>>> pre_tests={
        {{1,0}},
        {},
        {{1,2},{1,0},{2,0}}
    };
    vector<vector<vector<int>>> que_tests={
        {{0,1},{1,0}},
        {{1,0},{0,1}},
        {{1,0},{1,2}},
    };
    vector<vector<bool>> orders;
    for(int i=0;i<num.size();i++) orders.push_back(obj.checkIfPrerequisite(num[i],pre_tests[i],que_tests[i]));
    for(int i=0;i<orders.size();i++) {
        cout<<"[";
        for(int j=0;j<orders[i].size();j++) {
            cout<<(orders[i][j]?"true":"false");
            if(j<orders[i].size()-1) cout<<",";
        }
        cout<<"]\n";
    }
    return 0;
}