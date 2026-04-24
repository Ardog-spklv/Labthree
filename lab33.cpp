#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Эйлеровы многочлены для a = 1...10 (коэффициенты от x^0 до x^{a-1})
// Используем формулу: S(a,b) = b * (S(a-1,b) + S'(a-1,b))
long long binpow(long long base, int exp) {
    long long res = 1;
    while (exp--) res *= base;
    return res;
}

long long gcd(long long a, long long b) {
    while (b) { long long t = b; b = a % b; a = t; }
    return a < 0 ? -a : a;
}

int main() {
    int a, b;
    cin >> a >> b;
    
    if (b == 1) {
        cout << "infinity" << endl;
        return 0;
    }
    
    // Числа Эйлера 2-го рода для a
    long long E[11][11] = {0};
    E[1][0] = 1;
    for (int n = 2; n <= a; ++n) {
        for (int k = 0; k < n; ++k) {
            E[n][k] = (k + 1) * E[n-1][k] + (n - k) * (k > 0 ? E[n-1][k-1] : 0);
        }
    }
    
    long long numerator = 0;
    for (int k = 0; k < a; ++k) {
        numerator += E[a][k] * binpow(b, a - k);
    }
    
    long long denominator = binpow(b - 1, a + 1);
    
    long long g = gcd(numerator, denominator);
    numerator /= g;
    denominator /= g;
    
    cout << numerator;
    if (denominator != 1) cout << '/' << denominator;
    cout << endl;
    
    return 0;
}
