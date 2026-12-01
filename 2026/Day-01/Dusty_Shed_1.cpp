#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    ifstream file("Day01.txt");
    string s;
    unordered_map<int, int> freq;

    while(getline(file, s)){
        freq[stoi(s)]++;
    }

    vector<pair<int, int>> v;
    for(auto &[num, cnt] : freq) {
        v.emplace_back(cnt, num);
    }

    sort(v.begin(), v.end(), greater<>());
    int total = 1;

    for(int i = 0; i < 3; i++) {
        total *= v[i].second;
    }

    cout << total;
}