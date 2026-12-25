#include <cstdio>
using namespace std;

typedef long long ll;
constexpr ll B1=131, B2=13131, M1=1e9+7, M2=1e9+9;

int len(char* s) {
    int len = 0;
    while (s[len] != '\0') len++;
    return len;
}

int rk(char* text, int n, char* substr, int m) {
    if (m == 0) return 0;
    if (n < m) return -1;

    ll ph1=0, ph2=0, wh1=0, wh2=0, p1=1, p2=1;
    for (int i=0; i<m; i++) {
        ph1 = (ph1*B1 + substr[i]) % M1;
        ph2 = (ph2*B2 + substr[i]) % M2;
        wh1 = (wh1*B1 + text[i]) % M1;
        wh2 = (wh2*B2 + text[i]) % M2;
        if (i) p1 = (p1*B1) % M1, p2 = (p2*B2) % M2;
    }

    for (int i=0; i<=n-m; i++) {
        if (wh1 == ph1 && wh2 == ph2) {
            int j = 0;
            while (j < m && text[i+j] == substr[j]) j++;
            if (j == m) return i;
        }
        if (i < n-m) {
            wh1 = (B1*(wh1 - text[i]*p1) + text[i+m]) % M1;
            wh2 = (B2*(wh2 - text[i]*p2) + text[i+m]) % M2;
            if (wh1 < 0) wh1 += M1; if (wh2 < 0) wh2 += M2;
        }
    }
    return -1;
}

int main() {
    char text[] = "efsfdsgfsgrgtgdvsgf", sub[] = "dsg";
    printf("Found at: %d\n", rk(text, len(text), sub, len(sub)));
    return 0;
}