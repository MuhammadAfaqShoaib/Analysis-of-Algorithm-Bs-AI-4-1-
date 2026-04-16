#include <iostream>
using namespace std;

int main() {
    int arr[10], count = 0;
    cout << "Enter 10 integers: ";
    for (int i = 0; i < 10; i++) {
        cin >> arr[i];
        if (arr[i] % 2 == 0)
            count++;
    }
    cout << "Number of even numbers: " << count << endl;
    return 0;
}