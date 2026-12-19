class Solution {
public:
    using p = pair<int, pair<int, int>>;

    vector<vector<int>> dir = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();

        vector<vector<int>> result(m, vector<int>(n, INT_MAX));

        priority_queue<p, vector<p>, greater<p>> pq;

        auto safe = [&](int a, int b) {
            return a >= 0 && b >= 0 && a < m && b < n;
        };

        result[0][0] = 0;
        pq.push({0, {0, 0}});

        while (not pq.empty()) {
            int diff = pq.top().first;
            auto coor = pq.top().second;
            pq.pop();

            int i = coor.first;
            int j = coor.second;

            for (auto& d : dir) {
                int i_ = i + d[0];
                int j_ = j + d[1];

                if (safe(i_, j_)) {
                    int absDiff = abs(heights[i][j] - heights[i_][j_]);
                    int maxDiff = max(diff, absDiff);

                    if (result[i_][j_] > maxDiff) {
                        result[i_][j_] = maxDiff;
                        pq.push({maxDiff,{i_,j_}});
                    }
                }
            }
        }

        return result[m - 1][n - 1];
    }
};