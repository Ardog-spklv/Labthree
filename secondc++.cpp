#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Meeting {
    int id;
    int start;
    int end;
};

bool compareByEnd(const Meeting& a, const Meeting& b) {
    return a.end < b.end;
}

int main() {
    int N;
    cin >> N;
    
    vector<Meeting> meetings(N);
    
    for (int i = 0; i < N; i++) {
        meetings[i].id = i + 1;
        cin >> meetings[i].start >> meetings[i].end;
    }
    
    // Сортируем по времени окончания
    sort(meetings.begin(), meetings.end(), [](const Meeting& a, const Meeting& b) {
        return a.end < b.end;
    });
    
    // Жадный алгоритм
    vector<int> selected;
    int lastEnd = 0;
    
    for (const auto& m : meetings) {
        if (m.start >= lastEnd) {
            selected.push_back(m.id);
            lastEnd = m.end;
        }
    }
    
    // Сортируем номера в порядке возрастания
    sort(selected.begin(), selected.end());
    
    // Вывод
    cout << selected.size() << ", ";
    for (size_t i = 0; i < selected.size(); i++) {
        if (i > 0) cout << " ";
        cout << selected[i];
    }
    cout << endl;
    
    return 0;
}
