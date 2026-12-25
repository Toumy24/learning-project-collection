#include <iostream>
#include <iomanip>
using namespace std;

typedef long long ll;
int main() {
    double t;
    constexpr ll daytime = 24 * 60 * 60 * 1000, hourtime = 60 * 60 * 1000, mintime = 60 * 1000;
    cin >> t;
    ll total_ms = 1ll * (t * 1000 + 0.5);

    ll D = total_ms / daytime;
    total_ms %= daytime;

    ll H = total_ms / hourtime;
    total_ms %= hourtime;

    ll M = total_ms / mintime;
    total_ms %= mintime;

    ll S = total_ms / 1000;
    ll MS = total_ms % 1000;

    cout << D << ":" << H << ":" << M << ":" << S << "." << setw(3) << setfill('0') << MS;
    return 0;
}