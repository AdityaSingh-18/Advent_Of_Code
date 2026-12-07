#include <bits/stdc++.h>
using namespace std;
#define int long long

int applyButton(int num, const string &button){
  if(button == "bksp"){
    return num / 10;
  }

  if(button == "oct"){
    stringstream ss;
    ss << oct << num;
    return stoll(ss.str());
  }

  if(button[0] == '*'){
    return num * stoll(button.substr(1));
  }

  if(button[0] == '/'){
    return num / stoll(button.substr(1));
  }

  if(button.find("->") != string::npos){
    int p = button.find("->");
    string a = button.substr(0, p);
    string b = button.substr(p + 2);
    string s = to_string(num);

    int pos = 0;
    while((pos = s.find(a, pos)) != string::npos){
      s.replace(pos, a.size(), b);
      pos += b.size();
    }

    return stoll(s);
  }

  return stoll(to_string(num) + button);
}

signed main(){
  ifstream file("Day05.txt");
  string s;
  vector<string> buttons;

  while(file >> s){
    buttons.push_back(s.substr(1, s.size() - 2));
  }

  queue<int> q;
  vector<bool> visited(10000, false);
  int sum = 0;

  q.push(0);
  visited[0] = true;

  while(!q.empty()){
    int num = q.front();
    q.pop();

    sum += num;
    for(auto &button : buttons){
      int next = applyButton(num, button);

      if(next > 9999 || next < 0)  continue;

      if(!visited[next]){
        visited[next] = true;
        q.push(next);
      }
    }
  }

  cout << sum;
}