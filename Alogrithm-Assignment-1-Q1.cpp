#include <iostream>
using namespace std;

int main() {
    int a, b, c, smallest;
    cout << "Enter three numbers: ";
    cin >> a >> b >> c;
    smallest = a;
    if (b < smallest)
        smallest = b;
    if (c < smallest)
        smallest = c;
    cout << "Smallest number is: " << smallest << endl;
    return 0;
}