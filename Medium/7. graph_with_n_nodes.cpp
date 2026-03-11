//HACK WITH INFI
//Compiler - C++
//Problem 7 :
/* You are given a graph with n nodes. Initially, the
graph is disconnected, meaning it contains zero
edges.
Each node has a value written on it such that the ith
node has a value i.
We say that a range [l, r] is covered in a set s, if for
each i from l to r, i appears in s.
Now, let’s define beauty(s), as the minimum
number of covered ranges, such that each element
of s belongs to at least one of these ranges. For
example: beauty([1, 2, 4, 5, 8, 11]) = 4 (covered
ranges are [1, 2], [4, 5], [8] and [11]).
You have to process q queries that are either of the
following types:
• Type 1 - (1, i, j): Add an edge between i and j.
• Type 2 - (2, u, 0): Find the number of covered
ranges in the connected component of u.
Find the sum of answers to all type 2 queries. */

#include <bits/stdc++.h>
using namespace std;

int find_parent(int i, vector<int>& parent) {
    if(parent[i] == i) return i;
    return parent[i] = find_parent(parent[i], parent);
}

void add_edge(vector<int>& parent, int i, int j) {
    int parent_i = find_parent(i, parent);
    int parent_j = find_parent(j, parent);
    parent[parent_j] = parent_i;
}

int find_cons(int n, vector<int>& parent, int i) {
    vector<int> v;
    int parent_i = find_parent(i, parent);
    for(int a = 0; a <= n; a++) {
        if(find_parent(a) == parent_i) {
            v.push_back(a);
        }
    }
    sort(v.begin(), v.end());
    int count = 1;
    for(int a = 1; a < v.size(); a++) {
        if(v[a] - v[a-1] > 1) count++;
    }
    return count;
}

int main()
{
    int n, row, col;
    cin>>n>>row>>col;
    vector<vector<int>> q;
    while(n > 0) {
        int x = col;
        vector<int> temp;
        while(x > 0) {
            int a;
            cin>>a;
            temp.push_back(a);
            x--;
        }
        q.push_back(temp);
        n--;
    }
    vector<int> nums;
    vector<int> parent;
    for(int i = 1; i <= n; i++) {
        nums.push_back(i);
        parent.push_back(i);
    }
    int ans = 0;
    for(auto it: q) {
        if(it[0] == 1) add_edge(parent, it[1], it[2]);
        else ans += find_cons(n, parent, it[1]);
    }

    return 0;
}