#include<iostream>
#include<vector>
#include<queue>
#include<tuple>
#include<algorithm>
using namespace std;

/*
Approach: BFS / Priority Queue / Max Tracking
TC: O(mn log mn), m and n are rows and cols of heightMap
SC: O(mn log mn), m and n are rows and cols of heightMap
*/

class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m=heightMap.size();
        int n=heightMap[0].size();
        // Make Min Heap holding: {heightMap[r][c],r,c}
        priority_queue<tuple<int,int,int>,vector<tuple<int,int,int>>,greater<tuple<int,int,int>>> pq;
        // Make Visited Marker
        vector<vector<bool>> visited(m,vector<bool>(n,false));
        // Push Top and Bottom Row
        for(int i=0;i<n;i++) {
            pq.push({heightMap[0][i],0,i});
            pq.push({heightMap[m-1][i],m-1,i});
            visited[0][i]=true;
            visited[m-1][i]=true;
        }
        // Push Left and Right Col
        for(int i=1;i<m-1;i++) {
            pq.push({heightMap[i][0],i,0});
            pq.push({heightMap[i][n-1],i,n-1});
            visited[i][0]=true;
            visited[i][n-1]=true;
        }
        // Make Direction Tracker
        int dirs[4][2]={
            {-1,0},
            {0,-1},
            {1,0},
            {0,1}
        };
        // Track Flow
        int water=0;
        while(!pq.empty()) {
            auto [h,r,c]=pq.top();
            pq.pop();
            for(auto dir:dirs) {
                int nr=r+dir[0];
                int nc=c+dir[1];
                if(nr>=0&&nr<m&&nc>=0&&nc<n&&!visited[nr][nc]) {
                    if(heightMap[nr][nc]<h)
                        water+=(h-heightMap[nr][nc]);
                    pq.push({max(h,heightMap[nr][nc]),nr,nc});
                    visited[nr][nc]=true;
                }
            }
        }
        return water;
    }
};

int main() {
    Solution obj;
    vector<vector<vector<int>>> heightMaps={
        {
            {1,4,3,1,3,2},
            {3,2,1,3,2,4},
            {2,3,3,2,3,1}
        },
        {
            {3,3,3,3,3},
            {3,2,2,2,3},
            {3,2,1,2,3},
            {3,2,2,2,3},
            {3,3,3,3,3}
        }
    };
    for(auto heightMap:heightMaps) cout<<obj.trapRainWater(heightMap)<<'\n';
    return 0;
}