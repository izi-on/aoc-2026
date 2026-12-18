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
  vector<unordered_map<ll, ll>> track_prev(corners.size());

  for (int i = 0; i < corners.size(); i++) {
    auto corner = corners[i];
    deque<pair<ll, ll>> bfs;
    bfs.push_back({corner, 0});
    unordered_set<ll> visited;
    visited.insert(corner);
    track_prev[i][corner] = corner;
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
        track_prev[i][nb] = node;
      }
    }
  }

  ll center = -1;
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
      center = k;
    }
  }

  ll other_corner = track[0][corners[1]] > track[0][corners[2]] ? corners[2] : corners[1];
  unordered_map<ll, pair<ll,ll>> track_coord;

  ll cur = other_corner;
  ll count = 0;
  deque<ll> bfs;
  unordered_set<ll> visited;
  while (true) {
    track_coord[cur] = {0, count++};
    visited.insert(cur);
    bfs.push_back(cur);
    ll prev_cur = cur;
    cur = track_prev[0][cur];
    if (cur == prev_cur) break;
  };

  while (!bfs.empty()) {
    ll n = bfs.size();
    for (int k = 0; k < n; k++) {
      auto node = bfs.front();
      bfs.pop_front();

      auto [i, j] = track_coord[node];
      for (auto nb : adj_list[node]) {
        if (visited.count(nb) > 0) {
          continue;
        }
        track_coord[nb] = {i+1, j};
        visited.insert(nb);
        bfs.push_back(nb);
      }
    }
  }

  auto offset = [&](unordered_map<ll, pair<ll,ll>> &track_coord, pair<ll, ll> offset){
    for (auto [node, coord] : track_coord) {
      track_coord[node] = {coord.first + offset.first, coord.second + offset.second};
    }
  };

  auto rotate = [&](unordered_map<ll, pair<ll,ll>> &track_coord){
    for (auto [node, coord] : track_coord) {
      track_coord[node] = {coord.second * -1, coord.first};
   }
  };

  auto reflection = [&](unordered_map<ll, pair<ll,ll>> &track_coord) {
    for (auto [node, coord] : track_coord) {
      track_coord[node] = {coord.first * -1, coord.second};
   }
  };

  auto neg = [&](pair<ll, ll> coord) -> pair<ll, ll> {
    return {coord.first * -1, coord.second * -1};
  };

  pair<ll,ll> dest1 = {47, 30};
  pair<ll,ll> dest2 = {29, 59};
  pair<ll,ll> dest3 = {56, 35};
  // pair<ll,ll> dest1 = {11, 20};
  // pair<ll,ll> dest2 = {10, 22};
  // pair<ll,ll> dest3 = {12, 20};

  const ll ANS = 2026;

  for (int i = 0 ; i < 2; i++) {
    reflection(track_coord);
    for (int i = 0; i < 4; i++) {
      rotate(track_coord);

      auto [i_1, j_1] = track_coord[1];
      pair<ll, ll> offset_1 = {dest1.first - i_1, dest1.second - j_1};
      offset(track_coord, offset_1);
      if (
        track_coord[1] == dest1
          && track_coord[2] == dest2
          && track_coord[3] == dest3
      ) {
        cout << track_coord[ANS].first << " " << track_coord[ANS].second << endl;
        exit(0);
      }
      offset(track_coord, neg(offset_1));
    }
  }

}
