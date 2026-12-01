#include <bits/stdc++.h>

constexpr int max_n = 500'000;

std::pair<int, int> M[max_n];
std::pair<int, int> K[max_n];

int POZYCJA  [max_n];
int AUTORYTET[max_n];

int main() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);

    // Laduj
    int n; std::cin >> n; for (int i = 0; i < n; i++) {
        std::cin >> M[i].first >> M[i].second;
    } std::sort(M, M + n);

    // Skaluj; W tym samym X bierzemy najwiekszy
    int cur_x = -1; int cur_pos = -1;
    for (int i = 0; i < n; i++) {
        if (M[i].first != cur_x) {
            cur_x   = M[i].first;
            cur_pos++;
        }
        POZYCJA[cur_pos]   = cur_x;
        AUTORYTET[cur_pos] = std::max(AUTORYTET[cur_pos], M[i].second);
    } cur_pos++;

    // Posortowana tablica {autorytet, pozycja} malejaco
    for (int i = 0; i < cur_pos; i++) K[i] = {AUTORYTET[i], i};
    std::sort(K, K + cur_pos, std::greater<>());
    int ans = 0; for (int k = 0; k < cur_pos; k++) {
        auto most = K[k];   // Naj autorytarny
        int x = most.second; int a = most.first;
        if (AUTORYTET[x] == -1) continue; // Juz skasowany

        // Idziemy w lewo
        int xi = x - 1; while (xi >= 0) {
            if (AUTORYTET[xi] == -1) break; // Juz skasowany
            int dx = std::abs(POZYCJA[x] - POZYCJA[xi]);
            int da = a - AUTORYTET[xi];
            if (dx <= da) {
                AUTORYTET[xi] = -1;
            }
            else break;
            xi--;
        }

        // Idziemy w prawo
        xi = x + 1; while (xi < cur_pos) {
            if (AUTORYTET[xi] == -1) break; // Juz skasowany
            int dx = std::abs(POZYCJA[x] - POZYCJA[xi]);
            int da = a - AUTORYTET[xi];
            if (dx <= da) {
                AUTORYTET[xi] = -1;
            }
            else break;
            xi++;
        }

        AUTORYTET[x] = -1;
        ans++;
    }

    std::cout << ans;
}
