class Solution {
  public:
    int maxProfit(vector<vector<int>> &jobs) {
        // code here
        //if overlap remove those
        sort(jobs.begin(),jobs.end());
        int mx=0;
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>>pq;
     
        for(auto j:jobs)
        {
            int start=j[0], end=j[1], profit= j[2];
            while(!pq.empty() && pq.top().first<=start)
            {
                mx=max(mx,pq.top().second);
                pq.pop();
                
            }
            pq.push({end, mx+profit});
        }
        while(!pq.empty())
        {
            mx=max(mx,pq.top().second);
            pq.pop();
        }
        return mx;
    }
};
