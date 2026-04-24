#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    // Префиксные суммы для быстрого подсчёта суммы отрезка
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        prefix[i + 1] = prefix[i] + a[i];
    }
    
    int pos = 0;                    // текущая позиция в массиве
    int lastOpponentTake = 0;       // сколько взял противник в предыдущем ходу
    long long scorePavel = 0, scoreVika = 0;
    bool pavelTurn = true;
    
    while (pos < n) {
        int maxK = min(m, n - pos);
        long long bestSum = LLONG_MIN;
        int bestK = 1;
        
        // Перебираем возможные k от 1 до maxK
        for (int k = 1; k <= maxK; ++k) {
            // Вариант 2: нельзя брать столько же, сколько взял противник в прошлом ходу
            if (k == lastOpponentTake) continue;
            
            long long sum = prefix[pos + k] - prefix[pos];
            
            if (sum > bestSum) {
                bestSum = sum;
                bestK = k;
            } else if (sum == bestSum && k < bestK) {
                bestK = k;
            }
        }
        
        // Применяем ход
        if (pavelTurn) {
            scorePavel += bestSum;
            lastOpponentTake = bestK;   // запоминаем, сколько взял Павел (для хода Вики)
        } else {
            scoreVika += bestSum;
            lastOpponentTake = bestK;   // запоминаем, сколько взяла Вика (для хода Павла)
        }
        
        pos += bestK;
        pavelTurn = !pavelTurn;
    }
    
    // Определяем победителя
    if (scorePavel > scoreVika) {
        cout << 1 << endl;
    } else {
        cout << 0 << endl;
    }
    
    return 0;
}
