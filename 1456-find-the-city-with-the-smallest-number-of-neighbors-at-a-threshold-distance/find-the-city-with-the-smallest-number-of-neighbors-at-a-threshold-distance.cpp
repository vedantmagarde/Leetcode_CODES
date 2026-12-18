class Solution {
public:
    vector<list<pair<int, int>>> g;

    void add_edge(int src, int dest, int wt) {
        g[src].push_back({dest, wt});
        g[dest].push_back({src, wt});
    }

    unordered_map<int, int> dijkstra(int src, int v) {
        unordered_set<int> vis;
        priority_queue<pair<int, int>, vector<pair<int, int>>,
                       greater<pair<int, int>>>
            pq; // dist,node
        vector<int> via(v);
        unordered_map<int, int> mp; // node , distance

        for (int i = 0; i < v; i++) {
            mp[i] = INT_MAX;
        }

        pq.push({0, src});
        mp[src] = 0;

        while (!pq.empty()) {
            auto curr = pq.top();
            pq.pop();
            if (!vis.count(curr.second)) {
                vis.insert(curr.second);

                for (auto neigh : g[curr.second]) {
                    if (!vis.count(neigh.first) &&
                        mp[neigh.first] > mp[curr.second] + neigh.second) {
                        pq.push({mp[curr.second] + neigh.second, neigh.first});

                        via[neigh.first] = curr.second;

                        mp[neigh.first] = mp[curr.second] + neigh.second;
                    }
                }
            }
        }
        return mp;
    }
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {

        g.resize(n);
        for (int i = 0; i < edges.size(); i++) {
            add_edge(edges[i][0], edges[i][1], edges[i][2]);
        }

        int count = INT_MAX;
        int ans = INT_MIN;

        for (int i = 0; i < n; i++) {
            int temp_count = 0;
            unordered_map<int, int> mp = dijkstra(i, n);

            for (auto& x : mp) {
                if (x.first != i && x.second <= distanceThreshold)
                    temp_count++;
            }

            if (temp_count <= count) {
                count = temp_count;
                ans = max(ans, i);
            }
        }

        return ans;
    }
};