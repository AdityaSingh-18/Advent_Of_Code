#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
  ifstream file("Day04.txt");
  string s, barcode;

  while(getline(file, s)){
    barcode += s;
  }
  
  int n = barcode.size();
  for(int k = 1; k <= n; k++){
    string pattern(k, '?');
    bool valid = true;

    for(int i = 0; i < n; i++){
      if(barcode[i] == '?')  continue;

      int pos = i % k;
      if(pattern[pos] == '?'){
        pattern[pos] = barcode[i];
      }
      else if(pattern[pos] != barcode[i]){
        valid = false;
        break;
      }
    }

    if(valid){
      cout << k << "\n";
      break;
    }
  }  
}