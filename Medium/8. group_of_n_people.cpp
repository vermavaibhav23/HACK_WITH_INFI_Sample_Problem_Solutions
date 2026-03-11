//HACK WITH INFI
//Compiler - C++
//Problem 8 :
/* A group of N people are seated around a circular
table to play a game.
The game involves jumping from one chair to
another. Each person sitting on chair i can jump A[i]
chairs to either the right or left in one jump where 0
< i < N+1.
Bob, sitting on chair X, needs to reach chair Y, where
the escape door is located.
Find the minimum number of jumps required to
reach chair Y from chair X. If this is impossible using
the given jump distances, then return -1. */

#include <bits/stdc++.h>
using namespace std;


int helper(vector<int>& nums, int src, int dest, vector<bool>& vis, vector<int>& dp) {
    if(vis[src]) return INT_MAX;
    if(src == dest) return 0;
    if(dp[src] != -1) return dp[src];
    vis[src] = true;
    int n = nums.size();

    int clock = (src + nums[src - 1]) % n;
    if(clock == 0) clock = n;

    int anticlock = (((src - nums[src - 1]) % n) + n) % n;
    if(anticlock == 0) anticlock = n;

    int right = helper(nums, clock, dest, vis, dp);
    int left = helper(nums, anticlock, dest, vis, dp);

    vis[src] = false;

    if(right == INT_MAX && left == INT_MAX) return INT_MAX;
    return dp[src] = min(right, left) + 1;
}

int main()
{
    int n, src, dest;
    cin>>n>>src>>dest;
    vector<bool> vis(n+1, false);
    vector<int> dp(n+1, -1);
    vector<int> nums;
    while(n > 0) {
        int x;
        cin>>x;
        nums.push_back(x);
        n--;
    }
    int ans = helper(nums, src,dest, vis, dp);
    if(ans == INT_MAX) ans = -1;
    cout<<ans<<endl;
    return 0;
}