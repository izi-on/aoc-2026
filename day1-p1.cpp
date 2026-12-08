#include <iostream>
#include <vector>

#define ll long long

using namespace std;

int main() {
  vector<ll> nums(1000);
  ll num;
  while (cin >> num) nums[num]++;
  ll ans = 1;
  for (int i = 0; i < 3; i++) {
    ll idx = max_element(nums.begin(), nums.end()) - nums.begin();
    ans *= idx;
    nums[idx] = 0;
  }
  cout << ans;
}
