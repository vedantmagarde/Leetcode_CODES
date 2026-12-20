class Twitter {
public:
    unordered_map<int, unordered_set<int>> mp; // user , followers
    vector<vector<pair<int, int>>> posts;      // user, <post by users>
    int time;
    Twitter() { posts.resize(501);
    time=0; }
    

    void postTweet(int userId, int tweetId) {
        posts[userId].push_back({time++, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        vector<int> ans;
        priority_queue<pair<int, int>> pq;

        for (int i = 0; i < 10 && (int)posts[userId].size() - i - 1 >= 0; i++) {
            pq.push(posts[userId][posts[userId].size() - i - 1]);
        }

        for (int followee : mp[userId]) {
            for (int i = 0; i < 10 && (int)posts[followee].size() - i - 1 >= 0; i++) {
                pq.push(posts[followee][posts[followee].size() - i - 1]);
            }
        }

while(not pq.empty()&& ans.size()<10){
    ans.push_back(pq.top().second);
    pq.pop();
}
        return ans;
    }

    void follow(int followerId, int followeeId) {
     if (followerId != followeeId)   mp[followerId].insert(followeeId);
        // list.push_back()
    }

    void unfollow(int followerId, int followeeId) { mp.erase(followerId); }
};

/**
 * Your Twitter object will be instantiated and called as such:
 * Twitter* obj = new Twitter();
 * obj->postTweet(userId,tweetId);
 * vector<int> param_2 = obj->getNewsFeed(userId);
 * obj->follow(followerId,followeeId);
 * obj->unfollow(followerId,followeeId);
 */