class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>> adj(n);
        for(auto edge:times){
            int s=edge[0]-1;
            int d=edge[1]-1;
            int w=edge[2];

            adj[s].push_back({d,w});
        }

        vector<int> dist(n,INT_MAX);

        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
        k--;
        dist[k]=0;
        
        pq.push({0,k});

        while(!pq.empty()){
            int d= pq.top().first;
            int node=pq.top().second;
            pq.pop();

            for(int i=0;i<adj[node].size();i++){
                int neighbour=adj[node][i].first;
                int weight=adj[node][i].second;
                
                if(d+weight < dist[neighbour]){
                    dist[neighbour]=d+weight;
                    pq.push({dist[neighbour],neighbour});
                }
            }
        }
        int ans=0;
        for(int i=0;i<n;i++){
            if(dist[i]==INT_MAX){
                return -1;
            }
            ans=max(ans,dist[i]);
        }
        return ans;

    }
};