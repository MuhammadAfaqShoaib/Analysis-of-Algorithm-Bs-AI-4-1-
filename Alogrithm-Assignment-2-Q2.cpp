#include <iostream>
#include <cmath>
using namespace std;

int main() {
    double a1, d, S;
    cout << "Enter first term, common difference, sum: ";
    cin >> a1 >> d >> S;

    if (d == 0) {
        // ... same as before, but ensure #include <cmath> for fabs
    } else {
        // Solve quadratic: (d/2)n^2 + (a1 - d/2)n - S = 0
        double A = d / 2.0;
        double B = a1 - d / 2.0;
        double C = -S;
        double disc = B*B - 4*A*C;
        if (disc < -1e-9) {
            cout << "No real solution\n";
            return 0;
        }
        disc = fmax(disc, 0.0);
        double n1 = (-B + sqrt(disc)) / (2*A);
        double n2 = (-B - sqrt(disc)) / (2*A);
        // Check which n is positive integer (within tolerance)
        for (double n_candidate : {n1, n2}) {
            if (n_candidate > 0 && fabs(n_candidate - round(n_candidate)) < 1e-9) {
                int n = (int)round(n_candidate);
                double y = a1 + (n-1)*d;
                cout << "N = " << n << ", y = " << y << endl;
                return 0;
            }
        }
        cout << "No integer solution\n";
    }
    return 0;
}