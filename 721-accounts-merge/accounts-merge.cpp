class Solution {
public:
    int find(vector<int>& par, int x) {
        return par[x] = par[x] == x ? x : find(par, par[x]);
    }

    void Union(vector<int>& par, vector<int>& rank, int a, int b) {
        a = find(par,a);
        b = find(par,b);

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
    vector<vector<string>> accountsMerge(vector<vector<string>>& acc) {
        int v = acc.size();

        vector<int> par(v, 0);
        vector<int> rank(v, 1);
        for (int i = 0;i < v; i++) {
            par[i] = i;
        }

        unordered_map<string, int> mp;

        for (int i = 0; i < v; i++) {
            for (int j = 1; j < acc[i].size(); j++) {
                string email = acc[i][j];
                if (mp.find(email) == mp.end()) {
                    mp[email] = i;
                } else {
                    Union(par, rank, i, mp[email]);
                }
            }
        }

        vector<vector<string>> group(v);
        for (auto x : mp) {
            int root=find(par,x.second);
            group[root].push_back(x.first);
        }

        vector<vector<string>> ans;
        for (int i = 0; i < group.size(); i++) {
            if (group[i].empty())
                continue;

            sort(group[i].begin(), group[i].end());
            vector<string>temp;
           temp.push_back(acc[i][0]);

            for(int j=0;j<group[i].size();j++){
                temp.push_back(group[i][j]);
            }
            ans.push_back(temp);
        }

        return ans;
    }
};