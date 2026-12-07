#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day06.txt");
  string s;
  unordered_map<int, unordered_set<int>> adj;

  while(getline(file, s)){
    replace(s.begin(), s.end(), '-', ' ');
    replace(s.begin(), s.end(), ',', ' ');

    stringstream ss(s);
    int u, v;

    if(!(ss >> u))  continue;
    adj[u];

    while(ss >> v){
      adj[u].insert(v);
      adj[v].insert(u);
    }
  }

  queue<int> q;
  unordered_map<int, int> dist;
  
  for(auto &[node, neighbours] : adj){
    if(neighbours.size() <= 2){
      q.push(node);
      dist[node] = 0;
    }
  }

  int ans = 0;
  while(!q.empty()){
    int node = q.front();
    q.pop();

    ans = node;
    for(auto next : adj[node]){
      if(dist.find(next) == dist.end()){
        dist[next] = dist[node] + 1;
        q.push(next);
      }
    }
  }

  cout << ans;
}