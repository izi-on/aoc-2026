#include <cassert>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

#define ll long long

using namespace std;

int main() {

  unordered_map<ll, unordered_set<ll>> adj_list;
  string line;

  while (cin >> line) {
    ll phase = 0;
    string num1_s;
    ll num1;
    string num2_s;
    vector<ll> nums;
    char inp;
    stringstream stream(line);
    while (stream >> inp) {
      if (inp == '-') {
        phase = 1;
        num1 = stol(num1_s);
        continue;
      }
      if (inp == ',') {
        nums.push_back(stol(num2_s));
        num2_s = "";
        continue;
      }
      switch (phase) {
        case 0:
          num1_s += inp;
        break;
        case 1:
          num2_s += inp;
        break;
      }
    }
    nums.push_back(stol(num2_s));

    for (auto nb : nums) {
      adj_list[num1].insert(nb);
      adj_list[nb].insert(num1);
    }
  }

  vector<ll> corners;
  for (auto [k, v] : adj_list) {
    if (v.size() == 2) {
      corners.push_back(k);
    }
  }

  assert(corners.size() == 4 || corners.size() == 2);

  vector<unordered_map<ll, ll>> track(corners.size());

  for (int i = 0; i < corners.size(); i++) {
    auto corner = corners[i];
    deque<pair<ll, ll>> bfs;
    bfs.push_back({corner, 0});
    unordered_set<ll> visited;
    visited.insert(corner);
    while (!bfs.empty()) {
      auto [node, dist] = bfs.back();
      bfs.pop_back();
      track[i][node] = dist;
      for (auto nb : adj_list[node]) {
        if (visited.count(nb) > 0) {
          continue;
        }
        visited.insert(nb);
        bfs.push_front({nb, dist+1});
      }
    }
  }

  for (auto [k, v] : adj_list) {
    auto dist = track[0][k];
    bool works = true;
    for (int i = 1; i < corners.size(); i++) {
      auto dist2 = track[i][k];
      if (dist != dist2) {
        works = false;
        break;
      }
    }
    if (works) {
      cout << k << endl;
    }
  }
}
