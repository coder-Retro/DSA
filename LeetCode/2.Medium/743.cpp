#include<iostream>
#include<vector>
#include<queue>
#include<utility>
#include<climits>
#include<algorithm>
using namespace std;

/*
Approach: Dijkstra's Algorithms / Priority Queue
TC: O(e log n), n and e are nodes and edges in the graph
SC: O(n+e), n and e are nodes and edges in the graph
*/

class Solution {
    vector<int> dijkstra(const vector<vector<pair<int,int>>>& g, int source) {
        vector<int> dists(g.size(),INT_MAX);
        dists[source]=0;
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
        pq.push({0,source});
        while(!pq.empty()) {
            auto [d,u]=pq.top();
            pq.pop();
            if(d>dists[u]) continue;
            for(const auto& [v,w]:g[u]) {
                if(dists[u]+w<dists[v]) {
                    dists[v]=dists[u]+w;
                    pq.push({dists[v],v});
                }
            }
        }
        return dists;
    }
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>> graph(n+1);
        for(const auto& e:times) graph[e[0]].push_back({e[1],e[2]});
        vector<int> dists=dijkstra(graph,k);
        int maxT=0;
        for(int i=1;i<=n;i++) maxT=max(maxT,dists[i]);
        return maxT==INT_MAX?-1:maxT;
    }
};

int main() {
    Solution obj;
    vector<vector<vector<int>>> tests={
        {{2,1,1},{2,3,1},{3,4,1}},
        {{1,2,1}},
        {{1,2,1}}
    };
    vector<pair<int,int>> n_k={
        {4,2},
        {2,1},
        {2,2}
    };
    for(int i=0;i<tests.size();i++)
        cout<<obj.networkDelayTime(tests[i],n_k[i].first,n_k[i].second)<<'\n';
    return 0;
}