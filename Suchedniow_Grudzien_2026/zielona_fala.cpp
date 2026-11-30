#include <bits/stdc++.h>
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int cnt = 0, ans = 0, cur = 0;
    int n; std::cin >> n; while (n--) {
        char c; std::cin >> c;
        if (c == '0') {
            cur = 0;
        }
        else {
            cnt++; cur++;
            ans = std::max(ans, cur);
        }
    }
    std::cout << cnt << ' ' << ans;
}