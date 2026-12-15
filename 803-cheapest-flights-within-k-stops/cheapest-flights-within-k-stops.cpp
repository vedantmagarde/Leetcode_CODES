class Solution {
public:
    vector<list<pair<int, int>>> g;

    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst,
                          int k) {
        int v = n;
        g.resize(v);

        for (int i = 0; i < flights.size(); i++) {
            int s = flights[i][0], d = flights[i][1], wt = flights[i][2];
            g[s].push_back({d, wt});
        }

        vector<int> minCost(v, INT_MAX);
        minCost[src] = 0;

        queue<pair<int, int>> q; // nodes, cost so far;
        q.push({src, 0});
        int steps = 0;
        while (not q.empty() && steps <= k) {

            int size = q.size();
            while (size--) {

                auto [curr, cost] = q.front();
                q.pop();

                for (auto& [neigh, wt] : g[curr]) {
                    if (cost + wt <= minCost[neigh]) {
                        minCost[neigh] = cost + wt;
                        q.push({neigh, minCost[neigh]});
                    }
                }
            }
            steps++;
        }

        return minCost[dst] == INT_MAX ? -1 : minCost[dst];
    }
};