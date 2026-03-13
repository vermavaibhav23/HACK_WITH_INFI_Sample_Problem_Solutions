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

void add_edge(vector<int>& parent, int i, int j, vector<int>& beauty, vector<int>& left, vector<int>& right) {
    int parent_i = find_parent(i, parent);
    int parent_j = find_parent(j, parent);

    int beauti = beauty[parent_i] + beauty[parent_j];
    if((right[parent_i] + 1 == left[parent_j]) || right[parent_j] + 1 == left[parent_i]) beauti--;
    beauty[parent_i] = beauti;

    left[parent_i] = min(left[parent_i], left[parent_j]);
    right[parent_i] = max(right[parent_i], right[parent_j]);

    parent[parent_j] = parent_i;
}



int main()
{
    int n, row, col;
    cin>>n>>row>>col;
    vector<vector<int>> q;
    int N = n;
    while(N > 0) {
        int x = col;
        vector<int> temp;
        while(x > 0) {
            int a;
            cin>>a;
            temp.push_back(a);
            x--;
        }
        q.push_back(temp);
        N--;
    }
    vector<int> beauty(n+1, 1);
    vector<int> left(n+1);
    vector<int> right(n+1);
    for(int i = 0; i < n+1; i++) {left[i] = i; right[i] = i;}
    vector<int> parent;
    for(int i = 0; i <= n; i++) {
        parent.push_back(i);
    }
    int ans = 0;
    for(auto it: q) {
        if(it[0] == 1) add_edge(parent, it[1], it[2], beauty, left, right);
        else ans += beauty[find_parent(it[1], parent)];
    }
    cout << ans << endl;

    return 0;
}