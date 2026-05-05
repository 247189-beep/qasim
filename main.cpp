#include <iostream>

using namespace std;

/** * extern "C" tells the compiler:
 * 1. Don't "mangle" the name (keep it exactly as _add_asm).
 * 2. Look for the definition outside this file (in our .s file).
 */
extern "C" {
    int add_asm(int a, int b);
}

int main() {
    int num1, num2, sum;

    cout << "--- Part 2: External Assembly ---" << endl;
    cout << "Enter first integer: ";
    cin >> num1;
    cout << "Enter second integer: ";
    cin >> num2;
    sum = add_asm(num1, num2);

    cout << "\nResult from Assembly: " << sum << endl;

    return 0;
}