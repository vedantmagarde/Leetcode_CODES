class Solution {
public:
    int find(vector<int>& par, int x) {
        return par[x] = par[x] == x ? x : find(par, par[x]);
    }

    void Union(vector<int>& par, vector<int>& rank, int a, int b) {
        a = find(par, a);
        b = find(par, b);

        if (a == b)
            return;
        if (rank[a] >= rank[b]) {
            rank[a]++;
            par[b] = a;
        } else {
            rank[b]++;
            par[a] = b;
        }
    }
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int r = accounts.size();

        vector<int> rank(r, 1);
        vector<int> par(r, 0);
        for (int i = 0; i < r; i++) {
            par[i] = i;
        }

        unordered_map<string, int> emailToAcc;

        for (int i = 0; i < r; i++) {
            for (int j = 1; j < accounts[i].size(); j++) {
                string email = accounts[i][j];
                if (emailToAcc.find(email) == emailToAcc.end()) {
                    emailToAcc[email] = i;
                } else {
                    Union(par, rank, i, emailToAcc[email]);
                }
            }
        }

        vector<vector<string>> groups(r);
        for (auto x : emailToAcc) {
            int root = find(par, x.second);
            groups[root].push_back(x.first);
        }

        vector<vector<string>> ans;
        for (int i = 0; i < r; i++) {
            if (groups[i].empty())
                continue;

            sort(groups[i].begin(), groups[i].end());
            vector<string> temp;
            temp.push_back(accounts[i][0]);
            for (auto x : groups[i]) {
                temp.push_back(x);
            }
            ans.push_back(temp);
        }

        return ans;
    }
};