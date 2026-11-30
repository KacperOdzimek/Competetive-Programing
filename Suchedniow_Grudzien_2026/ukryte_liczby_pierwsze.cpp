#include <bits/stdc++.h>

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n; std::cin >> n; std::string str; std::cin >> str;

    std::set<int> P = {2, 3, 5};
    for (int i = 6; i < 9999; i++) {
        bool prime = true;
        for (int p : P) {
            if (i % p != 0) continue;
            prime = false; break;
        }
        if (prime) P.insert(i);
    }

    int ans = 0;
    for (int i = 0; i < n - 1; i++) {
        int fl = (int)str[i];
        int sl = (int)str[i + 1];
        int num = fl * 100 + sl;
        if (P.find(num) != P.end()) ans++;
    }

    std::cout << ans;
}