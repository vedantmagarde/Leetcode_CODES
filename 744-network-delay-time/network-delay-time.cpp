class Solution {
public:
    vector<list<pair<int, int>>> g; // node, wt
    unordered_set<int> vis;

    unordered_map<int, int> dijkstra(int src, int v) {
        priority_queue<pair<int, int>, vector<pair<int, int>>,
                       greater<pair<int, int>>>
            pq; // dist,node
        vector<int> via(v + 1);
        unordered_map<int, int> mp; // node , distance

        for (int i = 1; i <= v; i++) {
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

    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        int v = n;
        g.resize(v + 1, {});

        for (int i = 0; i < times.size(); i++) {
            g[times[i][0]].push_back({times[i][1], times[i][2]});
        }

        unordered_map<int, int> ans = dijkstra(k, v);

        int result = 0;
        for (auto x : ans) {

            if (x.second == INT_MAX)
                return -1;
            result = max(result, x.second);
        }

        return result;
    }
};