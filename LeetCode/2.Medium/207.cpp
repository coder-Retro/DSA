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
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> in_deg(numCourses,0);
        // Make Graph and Count Indegrees
        for(const auto& e:prerequisites) {
            graph[e[1]].push_back(e[0]);
            in_deg[e[0]]++;
        }
        // Enqueue Starters
        queue<int> q;
        for(int i=0;i<numCourses;i++) if(in_deg[i]==0) q.push(i);
        // Peel Graph and Count covered courses
        int covered=0;
        while(!q.empty()) {
            int course=q.front();
            q.pop();
            covered++;
            for(int next:graph[course]) {
                if(--in_deg[next]==0) q.push(next);
            }
        }
        return covered==numCourses;
    }
};

int main() {
    Solution obj;
    vector<int> num={2,2,20};
    vector<vector<vector<int>>> tests={
        {
            {1,0}
        },
        {
            {1,0},{0,1}
        },
        {
            {0,10},{3,18},{5,5},{6,11},{11,14},{13,1},{15,1},{17,4}
        }
    };
    for(int i=0;i<num.size();i++) cout<<(obj.canFinish(num[i],tests[i])?"true":"false")<<'\n';
    return 0;
}