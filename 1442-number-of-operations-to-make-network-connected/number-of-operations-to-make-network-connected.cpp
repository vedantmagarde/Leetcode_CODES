class Solution {
public:
int find(vector<int>&par,int x){
    return par[x]=par[x]==x?x:find(par,par[x]);
}

void Union(vector<int>&rank,vector<int>&par,int a,int b){
    a=find(par,a);
    b=find(par,b);

    if(a==b)return;

    if(rank[a]>=rank[b]){
        rank[a]++;
        par[b]=a;
    }else{
        rank[b]++;
        par[a]=b;
    }
}

    int makeConnected(int n, vector<vector<int>>& connections) {
        if(connections.size()<n-1)return -1;

        vector<int>rank(n,1);
        vector<int>par(n,0);
        for(int i=0;i<n;i++){
            par[i]=i;
        }

        for(int i=0;i<connections.size();i++){
            Union(rank,par,connections[i][0],connections[i][1]);
        }

        unordered_set<int>st;

        for(int i=0;i<n;i++){
            int x=find(par,par[i]);
            st.insert(x);
        }

        return st.size()-1;
    }
};