#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Equation{
  map<string, long double> a;
  long double x = 0, y = 0;
};

signed main(){
  ifstream file("Day07.txt");
  string s;
  unordered_map<string, Equation> basis;
  const long double EPS = 1e-12L;

  while(getline(file, s)){
    stringstream ss(s);
    string name, is, type, temp, a, b;

    if(!(ss >> name >> is >> type))  continue;

    Equation e;

    if(type == "between"){
      ss >> a >> temp >> b;

      e.a[name] += 2;
      e.a[a] -= 1;
      e.a[b] -= 1;
    }
    else{
      e.a[name] += 1;

      if(type == "at"){
        ss >> temp;
      }
      else{
        temp = type;
        ss >> is >> a;
        e.a[a] -= 1;
      }

      int p = temp.find(',');
      e.x = stoll(temp.substr(0, p));
      e.y = stoll(temp.substr(p + 1));
    }

    for(auto it = e.a.begin(); it != e.a.end();){
      if(abs(it->second) < EPS)
        it = e.a.erase(it);
      else
        ++it;
    }

    while(!e.a.empty()){
      auto it = e.a.begin();

      if(it->first == "X" && e.a.size() > 1)
        ++it;

      string name = it->first;
      long double c = it->second;

      if(!basis.count(name)){
        for(auto &[node, coef] : e.a)
          coef /= c;

        e.x /= c;
        e.y /= c;

        basis.emplace(name, move(e));
        break;
      }

      const auto &row = basis.at(name);

      for(auto &[node, coef] : row.a){
        e.a[node] -= c * coef;

        if(abs(e.a[node]) < EPS)
          e.a.erase(node);
      }

      e.x -= c * row.x;
      e.y -= c * row.y;
    }
  }

  cout << llround(basis.at("X").x) << "," << llround(basis.at("X").y);
}