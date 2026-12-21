#include <deque>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <vector>

using namespace std;

#define ll long long

struct Instruction {
  string word1;
  string word2;
  string word3;
  int type;
  pair<ll,ll> coord;
  int satisfied;

  bool operator<(const Instruction& o) const {
    return tie(type, word1) < tie(o.type, o.word1);
  }
};

pair<ll,ll> parseCoord(string coord) {
  stringstream scoord(coord);
  vector<string> nums;
  for (int i = 0; i < 2; i++) {
    string num;
    getline(scoord, num, ',');
    nums.push_back(num);
  }
  return {stol(nums[0]), stol(nums[1])};

}
int main() {
  string inp_a;
  unordered_map<string, vector<Instruction>> instructions;
  vector<string> parts;
  while (getline(cin, inp_a)) {
    stringstream s_inp(inp_a);
    string part_inp;
    while (getline(s_inp, part_inp, ' ')) {
      parts.push_back(part_inp);
    }

    if (parts[2] == "at") {
      Instruction inst{
  parts[0],
        "",
        "",
        0,
        parseCoord(parts[3])
      };
      instructions[inst.word1].push_back(
        inst
      );
    } else if (parts[2] == "between") {
      Instruction inst{
  parts[0],
        parts[3],
        parts[5],
        2,
        {-1,-1}
      };
      instructions[inst.word1].push_back(
        inst
      );

      Instruction inst2{
        parts[3],
        parts[5],
        parts[0],
        3,
        {-1,-1}
      };
      instructions[inst2.word1].push_back(
        inst2
      );


      Instruction inst3{
        parts[5],
        parts[3],
        parts[0],
        3,
        {-1,-1}
      };
      instructions[inst3.word1].push_back(
        inst3
      );
    } else if (parts[3] == "from") {
      Instruction inst{
  parts[0],
        parts[4],
        "",
        1,
        parseCoord(parts[2])
      };
      instructions[inst.word1].push_back(
        inst
      );

      Instruction inst2{
        parts[4],
        parts[0],
        "",
        1,
        {-parseCoord(parts[2]).first, -parseCoord(parts[2]).second}
      };
      instructions[inst2.word1].push_back(
        inst2
      );
    }

    parts.clear();
  }

  unordered_set<string> relevant;
  deque<string> leafs;
  unordered_set<string> done;
  unordered_map<string, pair<ll,ll>> coord_map;
  unordered_map<string, unordered_set<string>> dependencies;

  function<void(string)> discover_relevant = [&discover_relevant, &leafs, &relevant, &dependencies, &instructions, &coord_map](string current) -> void {
    if (relevant.count(current) > 0) return;
    relevant.insert(current);

    auto& insts = instructions[current];
    sort(insts.begin(), insts.end());

    for (auto instr : insts) {
      if (instr.type == 0) {
        leafs.push_back(instr.word1);
        coord_map[current] = instr.coord;
        break;
      } else if (instr.type == 1) {
        discover_relevant(instr.word2);
        dependencies[instr.word2].insert(instr.word1);
      } else if (instr.type == 2) {
        discover_relevant(instr.word3);
        dependencies[instr.word3].insert(instr.word1);
        discover_relevant(instr.word2);
        dependencies[instr.word2].insert(instr.word1);
      } else if (instr.type == 3) {
        discover_relevant(instr.word3);
        dependencies[instr.word3].insert(instr.word1);
        discover_relevant(instr.word2);
        dependencies[instr.word2].insert(instr.word1);
      }
    }
  };
  discover_relevant("X");

  while (!leafs.empty()) {
    auto n = leafs.size();
    for (int i = 0; i < n; i++) {
      auto cur = leafs.front();
      leafs.pop_front();

      if (done.count(cur) > 0) {
        cout << "skipping cuz already visited: " << cur << endl;
        continue;
      }

      cout << "at " << cur << endl;

      for (auto instr : instructions[cur]) {
        if (instr.type == 1 && instr.satisfied == 1) {
          auto prev = coord_map[instr.word2];
          coord_map[cur] = {prev.first + instr.coord.first, prev.second + instr.coord.second};
          break;
        } else if (instr.type == 2 && instr.satisfied == 2) {
          auto prev2 = coord_map[instr.word2];
          auto prev3 = coord_map[instr.word3];
          coord_map[cur] = {
            (prev2.first + prev3.first) / 2,
            (prev2.second + prev3.second) / 2
          };
          break;
        } else if (instr.type == 3 && instr.satisfied == 2) {
          auto prev2 = coord_map[instr.word2];
          auto prev3 = coord_map[instr.word3];
          coord_map[cur] = {
            -prev2.first + 2 * prev3.first,
            -prev2.second + 2 * prev3.second
          };
          break;
        }
      }

      for (auto dep : dependencies[cur]) {
        for (auto& instr : instructions[dep]) {
          if (instr.word2 != cur && instr.word3 != cur) continue;
          instr.satisfied++;
          cout << "queued: " << dep << ", satisfied: " << instr.satisfied << ", type: " << instr.type << endl;
          if (instr.type == 1 && instr.satisfied == 1) leafs.push_back(dep);
          if (instr.type == 2 && instr.satisfied == 2) leafs.push_back(dep);
          if (instr.type == 3 && instr.satisfied == 2) leafs.push_back(dep);
        }
      }

      done.insert(cur);

    }
  }

  cout << coord_map["X"].first << "," << coord_map["X"].second << endl;
}
