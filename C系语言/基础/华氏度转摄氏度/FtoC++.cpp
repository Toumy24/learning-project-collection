#include <iostream>
using namespace std;

int F_temp;

int main() {
    cin >> F_temp;
    const double C_temp = 5 * (F_temp - 32) / 9;
    cout << "Celsius =" << " " << static_cast<int>(C_temp) << endl;
    return 0;
}