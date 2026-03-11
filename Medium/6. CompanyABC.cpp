//HACK WITH INFI
//Compiler - C++
//Problem 6 :
/* A company ABC has N employees.
For some reason, the company’s building is a bit
weird.
• It has one office on each floor and in each
office works one employee.
• Each employee i works on the ith floor and
has skill Ai.
• Each employee can belong to at most one
team.
• Each team should have employees working
in consecutive floors from i to j. In other words,
the teams should be divided in such a way that no
employee of one team can walk into the project
space of another team.
ABC uses a metric which is called the expert
number which is calculated as the sum of all the
absent expert values from each team of employees.
The absent expert value of each team is the first skill
starting from 0 which is not present in the team.
It is given that a bigger expert number is a better
expert number. Hence, you need to divide the
employees into teams such that the company’s
expert number is as large as possible.
Find the maximum expert number that can be
obtained. */

#include <bits/stdc++.h>
using namespace std;

void helper(vector<int>& v) {
    int ans = 0;
    int r = 0;
    while(r < v.size()) {
        set<int> missing;
        unordered_set<int> visited;
        
        while(r < v.size() && visited.count(v[r]) == false) {
            visited.insert(v[r]);
            if(missing.count(v[r])) missing.erase(v[r]);
            if(visited.count(v[r] + 1) == false) missing.insert(v[r] + 1);
            r++;
        }
        cout<<" to b added = "<<*missing.begin()<<endl;
        if(visited.count(0)) ans += *missing.begin();
    }
    cout<<ans;
}
int main()
{
    int n;
    cin>>n;
    vector<int> v;
    while(n > 0) {
        int x;
        cin>>x;
        v.push_back(x);
        n--;
    }
    helper(v);
    return 0;
}