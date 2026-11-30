#include <iostream>
#include <vector>
#include <algorithm>

int sol(int P, std::vector<int> const& pesos){
    int sillas = 0, pesado = pesos.size() - 1, ligero = 0;
    while(ligero <= pesado){
        if(pesos[ligero] + pesos[pesado] <= P) ligero++;
        sillas++; pesado--;
    }
    return sillas;
}

int main(){
    int n, P, N;
    std::cin >> n;
    while(n--){
        std::cin >> P >> N;
        std::vector <int> pesos(N);
        for(int& i: pesos) std::cin >> i;
        std::sort(pesos.begin(), pesos.end());
        std::cout << sol(P, pesos) << "\n";
    }
    return 0;
}