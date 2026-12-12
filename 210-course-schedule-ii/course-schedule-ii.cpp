class Solution {
public:
    vector<list<int>> g;

    void add_edge(int src, int dest, bool bi_dir = true) {
        g[src].push_back(dest);
        if (bi_dir)
            g[dest].push_back(src);
    }

    void topo(vector<int>& ans, int v) {
        vector<int> indegree(v, 0);
        for (int i = 0; i < v; i++) {
            for (auto neigh : g[i])
                indegree[neigh]++;
        }

        queue<int> q;
        unordered_set<int> vis;

        for (int i = 0; i < v; i++) {
            if (indegree[i] == 0) {
                vis.insert(i);
                q.push(i);
            }
        }

        while (not q.empty()) {
            auto node = q.front();
            q.pop();
            ans.push_back(node);

            for (auto neigh : g[node]) {
                if (!vis.count(neigh)) {
                    indegree[neigh]--;

                    if (indegree[neigh] == 0) {
                        vis.insert(neigh);
                        q.push(neigh);
                    }
                }
            }
        }
    }
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        int v = numCourses;
        g.resize(v, list<int>());
        for (int i = 0; i < prerequisites.size(); i++) {
            add_edge(prerequisites[i][0], prerequisites[i][1], false);
        }
        vector<int> ans;

        topo(ans, v);

        reverse(ans.begin(), ans.end());

        return ans.size() == numCourses ? ans : vector<int>{};
    }
};