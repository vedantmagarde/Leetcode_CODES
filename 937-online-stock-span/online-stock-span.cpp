class StockSpanner {
public:
vector<int> arr;
    StockSpanner() {
        
    }
    
    int next(int price) {
        arr.push_back(price);

        int ans=0;
        int itr=arr.size()-1;

        while(itr>=0){
            if(arr[itr]>price) break;
            ans++;
            itr--;
        }

        return ans;
    }
};

/**
 * Your StockSpanner object will be instantiated and called as such:
 * StockSpanner* obj = new StockSpanner();
 * int param_1 = obj->next(price);
 */