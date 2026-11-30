#include <bits/stdc++.h>
using ll = long long;
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    ll ans = 1; ll ans_beg = 1; 
    ll cur = 1; ll cur_beg = 1; ll cur_last = LONG_LONG_MIN;
    ll n; std::cin >> n; n--; std::cin >> cur_last;
    for (int i = 2; i <= n + 1; i++) {
        ll x; std::cin >> x;
        if (x > cur_last) {
            cur++;
        }
        else {
            cur = 1;
            cur_beg = i;
        }
        if (ans < cur) {
            ans     = cur;
            ans_beg = cur_beg;
        }
        cur_last = x;
    }
    std::cout << ans << ' ' << ans_beg;
}   