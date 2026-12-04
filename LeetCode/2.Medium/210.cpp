#include<iostream>
#include<vector>
#include<queue>
using namespace std;

/*
Approach: Kahn's Algo / Topological Sort
TC: O(V+E)
SC: O(V+E)
*/

class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> in_deg(numCourses,0);
        // Make Graph and Count Indegrees
        for(const auto& e:prerequisites) {
            graph[e[1]].push_back(e[0]);
            in_deg[e[0]]++;
        }
        // Include Starters
        queue<int> q;
        vector<int> ans;
        for(int i=0;i<numCourses;i++) {
            if(in_deg[i]==0) {
                q.push(i);
                ans.push_back(i);
            }
        }
        // Peel Graph and Count covered courses
        int covered=0;
        while(!q.empty()) {
            int course=q.front();
            covered++;
            q.pop();
            for(int next:graph[course]) {
                if(--in_deg[next]==0) {
                    q.push(next);
                    ans.push_back(next);
                }
            }
        }
        if(covered==numCourses) return ans;
        return {};
    }
};

int main() {
    Solution obj;
    vector<int> num={2,4,1,3};
    vector<vector<vector<int>>> tests={
        {{1,0}},
        {{1,0},{2,0},{3,1},{3,2}},
        {},
        {{1,0},{1,2},{0,1}}
    };
    vector<vector<int>> orders;
    for(int i=0;i<num.size();i++) orders.push_back(obj.findOrder(num[i],tests[i]));
    for(int i=0;i<orders.size();i++) {
        cout<<"[";
        for(int j=0;j<orders[i].size();j++) {
            cout<<orders[i][j];
            if(j<orders[i].size()-1) cout<<",";
        }
        cout<<"]\n";
    }
    return 0;
}