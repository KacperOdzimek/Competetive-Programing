#include <bits/stdc++.h>
using hash = uint64_t;

std::vector<std::pair<hash, int>>   H;
std::vector<std::pair<hash, int>>   S;

// Put every range in S
// Entire word is returned
void from_word(const std::string& str, int id) {
    for (int b = 0; b < str.size(); b++) {
        hash h = 0; for (int i = b; i < str.size(); i++) {
            h *= 29; h += str[i] - 'a' + 1; 
            if (b != 0 || i < str.size() - 1) S.push_back({h, id});
            else {
                H.push_back({h, id});
                S.push_back({h, id});
            }
        }
    }
}

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    int n; std::cin >> n; for (int i = 0; i < n; i++) {
        std::string str; std::cin >> str; from_word(str, i);
    }

    std::sort(S.begin(), S.end());
    auto dup_itr = std::unique(S.begin(), S.end());
    S.erase(dup_itr, S.end());

    int ans = 0; for (auto [h, i] : H) {
        auto low_itr = std::lower_bound(S.begin(), S.end(), std::pair<hash, int>{h, 0});
        auto upp_itr = std::upper_bound(S.begin(), S.end(), std::pair<hash, int>{h, n});
        ans += std::abs(std::distance(upp_itr, low_itr)) - 1;
    }
    std::cout << ans;
}
