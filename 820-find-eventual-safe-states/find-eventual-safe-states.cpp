class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int v = graph.size();

        vector<int> outdegree(v, 0);
        vector<vector<int>> rev(v);

        for (int i = 0; i < v; i++) {
            outdegree[i] = graph[i].size();

            for (int neigh : graph[i]) {
                rev[neigh].push_back(i);
            }
        }

        queue<int> q;
        for (int i = 0; i < v; i++) {
            if (outdegree[i] == 0)
                q.push(i);
        }

        vector<bool> isSafe(v, false);
        while (not q.empty()) {
            int curr = q.front();
            q.pop();
            isSafe[curr] = true;

            for (int prev : rev[curr]) {
                if (--outdegree[prev] == 0)
                    q.push(prev);
            }
        }

        vector<int> ans;
        for (int i = 0; i < v; i++) {
            if (isSafe[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};