#include <bits/stdc++.h>
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int k; std::cin >> k; while (k--) {
        std::string str; std::cin >> str;
        bool res = str[0] == str[str.size() - 1];
        std::cout << (res ? "Ano!" : "Ne!") << '\n';
    }
}