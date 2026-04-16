#include <iostream>
using namespace std;

// Sub-algorithm as a function
int multiply(int a, int b) {
    return a * b;
}

int main() {
    int x, y;
    cout << "Enter two numbers: ";
    cin >> x >> y;
    int product = multiply(x, y);
    cout << "Product = " << product << endl;
    return 0;
}