#include<iostream>
#include<vector>
#include<queue>
#include<unordered_map>
using namespace std;

/*
Use Case:
Kahn's algorithm (Topological Sort) is a graph algorithm
used to produce a linear ordering of the nodes of a
Directed Acyclic Graph (DAG) such that for every directed
edge u -> v, node u always appears before node v in the
ordering. It is used wherever some tasks depend on other
tasks being completed first. Think of it like getting
dressed in the morning. You must wear socks before shoes
and trousers before a belt. Topological Sort tells you one
valid order in which to do everything so that no dependency
is ever violated. It works by using the indegree of each node,
which is the number of edges pointing into it. A node with an
indegree of 0 has no pending dependencies, so it is safe to
process right now. The algorithm (Kahn's Algorithm) pushes
all nodes with an indegree of 0 into a queue. Every time a
node is popped from the queue, it is added to the order and
removed from the graph by reducing the indegree of each of
its neighbors by 1. A neighbor whose indegree drops to 0
has had all of its dependencies completed, so it is pushed
into the queue. This repeats until the queue is empty.
However, if the graph contains a cycle, the nodes on the
cycle will always have a dependency on each other, so their
indegree never reaches 0 and they are never processed.
This is used to detect cycles: if the final order has fewer
than n nodes, a cycle exists and no valid ordering is
possible. The time complexity of Topological Sort is
O(V+E), where V and E are the number of vertices (nodes)
and edges respectively, since every vertex is pushed and
popped once and every edge is examined once while
calculating indegrees and once while reducing them. The
space complexity is O(V), due to the indegree array, the
queue and the order. Topological Sort is mainly used for
task scheduling, build systems, course prerequisites
(Course Schedule) and resolving package dependencies. Note
that a valid ordering is not necessarily unique, since
multiple nodes can have an indegree of 0 at the same time.
Examples:
LeetCode's Course Schedule I and II are initial (easy to understand)
examples of Topological Sort.
*/

/*
Approach: BFS / Queue
TC: O(V+E), V and E are vertices and edges
SC: O(V), V is vertices
*/

class Kahn {
public:
    vector<int> topologicalSort(int n,unordered_map<int,vector<int>>& graph) {
        vector<int> indegree(n,0);
        for(auto& [node,nbs]:graph)
            for(int nb:nbs) indegree[nb]++;
        queue<int> q;
        for(int i=0;i<n;i++) if(indegree[i]==0) q.push(i);
        vector<int> order;
        while(!q.empty()) {
            int node=q.front();
            q.pop();
            order.push_back(node);
            auto it=graph.find(node);
            if(it==graph.end()) continue;
            for(int nb:it->second) if(--indegree[nb]==0) q.push(nb);
        }
        if((int)order.size()!=n) return {}; // cycle detected
        return order;
    }
};

int main() {
    Kahn obj;
    int n=6;
    vector<vector<int>> edges={{2,3},{3,1},{4,0},{4,1},{5,0},{5,2}};
    unordered_map<int,vector<int>> graph;
    // Make Unweighted & Directed Graph
    for(auto& edge:edges) graph[edge[0]].push_back(edge[1]);
    // Calling Topological Sort
    vector<int> order=obj.topologicalSort(n,graph);
    cout<<"[";
    for(int node=0;node<(int)order.size();node++) {
        cout<<order[node]; // [4,5,0,2,3,1]
        if(node<order.size()-1) cout<<",";
    }
    cout<<"]\n";
    return 0;
}