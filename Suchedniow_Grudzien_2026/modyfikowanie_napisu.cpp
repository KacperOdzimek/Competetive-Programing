#include <bits/stdc++.h>
int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::string txt; std::cin >> txt; 
    while (true) {
        char t; std::cin >> t;
        if (t == 'Z') {
            char a, b; std::cin >> a >> b;
            for (int i = 0; i < txt.size(); i++) {
                if (txt[i] == a) txt[i] = b;
            }
        }
        if (t == 'D') {
            char c; std::cin >> c;
            txt.push_back(c);
        }
        if (t == 'U') {
            int n; std::cin >> n;
            txt.erase(txt.size() - n, n);
        }
        if (t == 'N') break;
    }
    std::cout << txt;
}
