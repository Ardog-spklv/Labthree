#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> numbers(N);
    
    // Считываем все числа
    for (int i = 0; i < N; ++i) {
        cin >> numbers[i];
    }
    
    int count = 0;
    
    // Считаем, сколько чисел равны предыдущему
    for (int i = 1; i < N; ++i) {
        if (numbers[i] == numbers[i - 1]) {
            count++;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
