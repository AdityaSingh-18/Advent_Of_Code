#include <bits/stdc++.h>
using namespace std;
#define int long long

unordered_map<int, int> bfs(
  int start,
  const unordered_map<int, unordered_set<int>> &adj
){
  queue<int> q;
  unordered_map<int, int> dist;

  q.push(start);
  dist[start] = 0;

  while(!q.empty()){
    int node = q.front();
    q.pop();

    for(auto next : adj.at(node)){
      if(!dist.count(next)){
        dist[next] = dist[node] + 1;
        q.push(next);
      }
    }
  }

  return dist;
}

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

    while(ss >> v){
      adj[u].insert(v);
      adj[v].insert(u);
    }
  }

  vector<int> corners;
  for(auto &[node, neighbours] : adj){
    if(neighbours.size() == 2){
      corners.push_back(node);
    }
  }

  int A = corners[0];
  auto dA = bfs(A, adj);
  int B = corners[1];

  for(auto node : corners){
    if(node != A && dA[node] < dA[B]){
      B = node;
    }
  }

  auto dB = bfs(B, adj);
  int L = dA[B];

  unordered_map<int, pair<int, int>> coords;
  for(auto &[node, neighbours] : adj){
    int x = (dA[node] - dB[node] + L) / 2;
    int y = dA[node] - x;

    coords[node] = {x, y};
  }

  for(int sw = 0; sw <= 1; sw++){
    for(int sx : {-1, 1}){
      for(int sy : {-1, 1}){

        auto transform = [&](int node){
          auto [x, y] = coords.at(node);
          if(sw)  swap(x, y);

          return make_pair(sx * x, sy * y);
        };

        auto [x1, y1] = transform(1);

        int tx = 47 - x1;
        int ty = 30 - y1;

        auto [x2, y2] = transform(2);
        auto [x3, y3] = transform(3);

        if(x2 + tx == 29 && y2 + ty == 59 &&
           x3 + tx == 56 && y3 + ty == 35){

          auto [x, y] = transform(2026);

          cout << x + tx << "," << y + ty;
          return 0;
        }
      }
    }
  }
}