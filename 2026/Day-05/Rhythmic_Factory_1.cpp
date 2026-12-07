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
  unordered_set<int> nums;

  while(file >> s){
    buttons.push_back(s.substr(1, s.size() - 2));
  }

  nums.insert(0);
  for(auto &b1 : buttons){
    int x = applyButton(0, b1);
    nums.insert(x);

    for(auto &b2 : buttons){
      int y = applyButton(x, b2);
      nums.insert(y);

      for(auto &b3 : buttons){
        int z = applyButton(y, b3);
        nums.insert(z);
      }
    }
  }

  int sum = 0;
  for(auto num : nums){
    sum += num;
  }

  cout << sum;
}