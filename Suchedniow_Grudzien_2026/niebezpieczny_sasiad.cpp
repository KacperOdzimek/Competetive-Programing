#include <bits/stdc++.h>
constexpr int max_n = 200'000;

int n;
int T[max_n];

int main(){
    std::cin.tie(0); std::ios_base::sync_with_stdio(0);
    std::cin >> n; for (int i = 0; i < n; i++) std::cin >> T[i];
    
    std::priority_queue<int> pq; 
    int r = 0, nast = 0, ruchy = 0;
    while(r < n){
        while (nast < n && nast <= r) {
            pq.push(T[nast++]);         // Patrzmy na kolejne klocki w pokryciu
        }
        r += 1 + pq.top(); pq.pop();    // Wez najwieksza
        ruchy++;
    }
    
    std::cout << ruchy;
}