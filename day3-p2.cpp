#include <iostream>
#include <string>
#include <vector>

#define ll long long

using namespace std;

int main() {
  string inp;
  ll line = 0;
  vector<string> grid;
  while (getline(cin, inp)) {
    grid.push_back(inp);
  }
  ll count = 0;
  auto rot = [&](pair<ll, ll> dir) -> pair<ll, ll> {
    return {dir.second, dir.first * -1};
  };
  for (int i = 0; i < grid.size(); i++) {
    for (int j = 0; j < grid[0].size(); j++) {
      if (grid[i][j] !='#') continue;
      for (int i2 = i; i2 < grid.size(); i2++) {
        for (int j2 = j+1; j2 < grid[0].size(); j2++) {
          if (grid[i2][j2] != '#') continue;
          pair<ll, ll> cur_coord = {i2, j2};
          pair<ll, ll> dir = {i2 - i, j2 - j};
          auto rotated = rot(dir);
          cur_coord = {cur_coord.first + rotated.first, cur_coord.second + rotated.second};
          if (cur_coord.first >= grid.size()
            || cur_coord.second >= grid[0].size()
            || cur_coord.first < 0
            || cur_coord.second < 0
            || grid[cur_coord.first][cur_coord.second] != '#') {
            continue;
          }
          rotated = rot(rotated);
          cur_coord = {cur_coord.first + rotated.first, cur_coord.second + rotated.second};
          if (cur_coord.first >= grid.size()
            || cur_coord.second >= grid[0].size()
            || cur_coord.first < 0
            || cur_coord.second < 0
            || grid[cur_coord.first][cur_coord.second] != '#') {
            continue;
          }
          count++;
        }
      }
    }
  }
  cout << count << endl;
}
