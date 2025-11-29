#include <iostream>
#include <vector>
using namespace std;

char YorN(int N, vector<int> L, int P, int Q, vector<int> R) {
    vector<pair<int, int>> pares;

    if (P != (int)L.size() || Q != (int)R.size()) return 'N';
    for (int x : L) if (x < 1 || x > N) return 'N';
    for (int x : R) if (x < 1 || x > N) return 'N';

    for (int i = 0; i < P-1; i++) {
        int a = L[i];
        int b = L[i+1];
        if (a == b) return 'N';
        pair<int,int> temp = {min(a,b), max(a,b)};
        for (auto p : pares) {
            if (temp == p) return 'N';
        }
        pares.push_back(temp);
    }

    for (int j = 0; j < Q-1; j++) {
        int c = R[j];
        int d = R[j+1];
        if (c == d) return 'N';
        pair<int,int> temp2 = {min(c,d), max(c,d)};
        for (auto p : pares) {
            if (temp2 == p) return 'N';
        }
        pares.push_back(temp2);
    }

    // Solo comprobar la conexión entre L y R si ambos existen
    if (P > 0 && Q > 0) {
        int z = L[P-1];
        int w = R[0];
        if (z == w) return 'N';
        pair<int,int> temp3 = {min(z,w), max(z,w)};
        for (auto p : pares) {
            if (temp3 == p) return 'N';
        }
    }

    return 'Y';
}

int main() {

    cout << "\nExample 1\n";
    cout << YorN(2, {}, 0, 0, {}) << " (Expected Y)\n";

    cout << "\nExample 2\n";
    cout << YorN(3, {2}, 1, 0, {}) << " (Expected Y)\n";

    cout << "\nExample 3\n";
    cout << YorN(3, {2,1}, 2, 2, {3,2}) << " (Expected Y)\n";

    cout << "\nExample 4\n";
    cout << YorN(3, {2,1}, 2, 1, {3}) << " (Expected N)\n";

    cout << "\nExample 5\n";
    cout << YorN(3, {2,1}, 2, 2, {2,1}) << " (Expected N)\n";

    cout << "\nExample 6\n";
    cout << YorN(3, {2,1}, 2, 2, {2,2}) << " (Expected N)\n";

    return 0;
}


