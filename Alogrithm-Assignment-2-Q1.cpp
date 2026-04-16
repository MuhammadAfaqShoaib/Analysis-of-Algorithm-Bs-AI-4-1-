#include <iostream>
#include <cmath>
using namespace std;

bool isInteger(double x) {
    return fabs(x - round(x)) < 1e-9;
}

int main() {
    double a1, d, S;
    cout << "Enter first term, common difference, sum: ";
    cin >> a1 >> d >> S;

    if (d == 0) {
        if (a1 == 0) {
            cout << "Infinite or invalid progression (all terms zero)\n";
        } else {
            double n = S / a1;
            if (isInteger(n) && n > 0) {
                cout << "Number of terms N = " << (int)n << endl;
                cout << "Last term y = " << a1 << endl;
            } else {
                cout << "No integer solution\n";
            }
        }
        return 0;
    }

    // Quadratic coefficients: d n^2 + (2a1 - d)n - 2S = 0
    double A = d;
    double B = 2*a1 - d;
    double C = -2*S;

    double delta = B*B - 4*A*C;
    if (delta < 0) {
        cout << "No real solution\n";
        return 0;
    }

    double sqrt_delta = sqrt(delta);
    double n1 = (-B + sqrt_delta) / (2*A);
    double n2 = (-B - sqrt_delta) / (2*A);

    double n = -1;
    if (n1 > 0 && isInteger(n1)) n = n1;
    else if (n2 > 0 && isInteger(n2)) n = n2;

    if (n > 0) {
        double y = a1 + (n-1)*d;
        cout << "Number of terms N = " << (int)n << endl;
        cout << "Last term y = " << y << endl;
    } else {
        cout << "No positive integer n found\n";
    }

    return 0;
}