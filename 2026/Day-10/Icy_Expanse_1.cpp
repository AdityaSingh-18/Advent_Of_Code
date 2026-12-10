#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Edge{
  int to, rev, cap, cost;
};

struct MCMF{
  vector<vector<Edge>> g;

  MCMF(int n): g(n){}

  void addEdge(int u, int v, int cap, int cost){
    Edge a{v, (int)g[v].size(), cap, cost};
    Edge b{u, (int)g[u].size(), 0, -cost};

    g[u].push_back(a);
    g[v].push_back(b);
  }

  int solve(int src, int sink, int robots){
    int n = g.size(), total = 0;
    const int INF = LLONG_MAX / 4;

    for(int flow = 0; flow < robots; flow++){
      vector<int> dist(n, INF), par(n, -1), pe(n);
      vector<bool> inq(n, false);
      queue<int> q;

      dist[src] = 0;
      q.push(src);
      inq[src] = true;

      while(!q.empty()){
        int u = q.front();
        q.pop();
        inq[u] = false;

        for(int i = 0; i < g[u].size(); i++){
          auto &e = g[u][i];

          if(e.cap == 0 || dist[u] + e.cost >= dist[e.to])
            continue;

          dist[e.to] = dist[u] + e.cost;
          par[e.to] = u;
          pe[e.to] = i;

          if(!inq[e.to]){
            q.push(e.to);
            inq[e.to] = true;
          }
        }
      }

      if(par[sink] == -1) return -1;

      total += dist[sink];

      for(int v = sink; v != src; v = par[v]){
        auto &e = g[par[v]][pe[v]];

        e.cap--;
        g[v][e.rev].cap++;
      }
    }

    return total;
  }
};

int solveRegion(const vector<string> &v){
  int n = v.size(), m = v[0].size();
  int src = n * m, sink = src + 1;
  int robots = 0;

  MCMF mf(sink + 1);

  int dx[] = {-1, 0, 1, 0};
  int dy[] = {0, 1, 0, -1};

  for(int i = 0; i < n; i++)
    for(int j = 0; j < m; j++)
      robots += v[i][j] == '@';

  for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
      if(v[i][j] == '#') continue;

      int u = i * m + j;

      if(v[i][j] == '@')
        mf.addEdge(src, u, 1, 0);

      if(v[i][j] == 'S')
        mf.addEdge(u, sink, 1, 0);

      for(int d = 0; d < 4; d++){
        int x = i + dx[d], y = j + dy[d];

        if(x < 0 || x >= n || y < 0 || y >= m)
          continue;

        if(v[x][y] == '#') continue;

        mf.addEdge(u, x * m + y, robots, 1);
      }
    }
  }

  return mf.solve(src, sink, robots);
}

signed main(){
  ifstream file("Day10.txt");
  string s;
  vector<string> v;
  int ans = 1;

  while(getline(file, s)){
    if(!s.empty() && s.back() == '\r')
      s.pop_back();

    if(s.empty()){
      if(v.empty()) continue;

      int moves = solveRegion(v);

      if(moves < 0){
        cout << "No solution";
        return 0;
      }

      ans *= moves;
      v.clear();
    }
    else{
      v.push_back(s);
    }
  }

  if(!v.empty()){
    int moves = solveRegion(v);

    if(moves < 0){
      cout << "No solution";
      return 0;
    }

    ans *= moves;
  }

  cout << ans;
}