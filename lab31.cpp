#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

double func(double x) {
    if (x >= -5 && x <= -3)
        return -0.5 * (x + 3) * (x + 3) + 2;
    else if (x >= -3 && x <= -1)
        return -x - 1;
    else if (x >= -2 && x <= -1)
        return sqrt(1 - (x + 2) * (x + 2));
    else if (x >= -1 && x <= 1)
        return -0.5 * x - 0.5;
    else if (x >= 1 && x <= 2)
        return -2 + sqrt(1 - (x - 1) * (x - 1));
    else if (x >= 2 && x <= 3)
        return -x;
    else if (x >= 3 && x <= 5)
        return 0.5 * (x - 3) * (x - 3) - 3;
    else
        return NAN;
}

int main() {
    double x_start = -5.0;
    double x_end = 5.0;
    double step = 0.2;

    cout << fixed << setprecision(4);
    cout << "┌────────────┬────────────┐\n";
    cout << "│     x      │     y      │\n";
    cout << "├────────────┼────────────┤\n";

    for (double x = x_start; x <= x_end + 1e-9; x += step) {
        double y = func(x);
        cout << "│ " << setw(10) << x << " │ " << setw(10) << y << " │\n";
    }

    cout << "└────────────┴────────────┘\n";
    return 0;
}
