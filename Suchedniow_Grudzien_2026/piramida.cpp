#include <bits/stdc++.h>
constexpr int max_n = 2000;

int     C;                  // Ilosc butelek
int     n, k;               // Z zadania 
short   A[max_n][max_n];    // Butelki z wejscia

void load() {
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n >> k; 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i + 1; j++) {
            std::cin >> A[i][j];
        }
    }
}

// Lewa  = (-1 rzad, -1 kolumna)
// Prawa = (-1 rzad, 0  kolumna)

short ACC[max_n][max_n];    // Ilosc by zdjac
int rec(int i, int j) {
    if (A[i][j] == 0) return 0; // Zla komorka

    // Dodaj do siebie z lewej gornej jezeli istnieje
    int li = i - 1; int lj = j - 1;
    if (li >= 0 && lj >= 0) {
        ACC[i][j] += ACC[li][lj];
    }
    // Idz w prawo i gore, dodaj dlugosc
    int ri = i - 1; int rj = j;
    if (ri >= 0 && rj >= 0) {
        int len = rec(ri, rj);
        ACC[i][j] += len + 1;
        return len + 1;
    }
    // Prawa krawedz
    ACC[i][j] = 1;
    return 1;
}
void acc_calc() {
    // Idziemy po dolnym pietrze
    for (int j = 0; j < n; j++) rec(n - 1, j);
}

short pick() {
    short ans = 1 << 14;   // Nieosiagalne
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i + 1; j++) {
            int req = ACC[i][j];
            if (req > k) continue;
            ans = std::min(ans, A[i][j]);
        }
    }
    return ans;
}

int main() {
    load();
    acc_calc();
    std::cout << pick();
}
