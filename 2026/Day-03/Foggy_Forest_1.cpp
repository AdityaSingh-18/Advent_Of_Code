#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day03.txt");
  string s;
  vector<string> v;
  
  while(getline(file, s)){
    v.push_back(s);
  }

  int count = 0;
  for (int i = 0; i < v[0].size(); i++) {
    for (int j = 0; j < v.size() - 1; j++) {
      if(v[i][j] == '#') {
        for (int k = 1; k < min(v[0].size() - i, v.size() - j); k++) {
          if(v[i][j + k] == '#' && v[i + k][j] == '#' && v[i + k][j + k] == '#') {
            count++;
          }
        }
      }
    }
  }

  cout << count;
}