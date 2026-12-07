#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Instruction{
  string type, a, b;
  int x = 0, y = 0;
};

unordered_map<string, Instruction> instructions;
unordered_map<string, pair<int, int>> memo;

pair<int, int> dfs(string name){
  if(memo.count(name)){
    return memo[name];
  }

  auto &in = instructions.at(name);

  if(in.type == "at"){
    return memo[name] = {in.x, in.y};
  }

  if(in.type == "from"){
    auto [x, y] = dfs(in.a);
    return memo[name] = {x + in.x, y + in.y};
  }

  auto [x1, y1] = dfs(in.a);
  auto [x2, y2] = dfs(in.b);

  return memo[name] = {(x1 + x2) / 2, (y1 + y2) / 2};
}

signed main(){
  ifstream file("Day07.txt");
  string s;

  while(getline(file, s)){
    stringstream ss(s);
    string name, is, type, temp;

    if(!(ss >> name >> is >> type))  continue;

    Instruction in;
    if(type == "at"){
      in.type = "at";
      ss >> temp;

      int p = temp.find(',');
      in.x = stoll(temp.substr(0, p));
      in.y = stoll(temp.substr(p + 1));
    }
    else if(type == "between"){
      in.type = "between";
      ss >> in.a >> temp >> in.b;
    }
    else{
      in.type = "from";

      int p = type.find(',');
      in.x = stoll(type.substr(0, p));
      in.y = stoll(type.substr(p + 1));

      ss >> temp >> in.a;
    }

    instructions[name] = in;
  }

  auto [x, y] = dfs("SHOVEL");
  cout << x << "," << y;
}