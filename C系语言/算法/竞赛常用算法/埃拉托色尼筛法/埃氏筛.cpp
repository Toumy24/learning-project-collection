#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int MAXN = 1000;
    bool isPrime[MAXN + 1];//标记数组
    int primes[MAXN];//素数数组
    int cnt = 0;//素数计数器

    for (int i = 0; i <=  MAXN; i++) {
        isPrime[i] = true;//假设：把所有数字标记为素数
    }

    isPrime[0] = false;
    isPrime[1] = false;

    //埃氏筛
    int sqrtN = static_cast<int>(sqrt(MAXN)); //筛到根号下n
    for (int i = 2; i <= sqrtN; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                isPrime[j] = false;
            }
        }
    }

    //对素数进行存储
    for (int i = 2; i <= MAXN; i++) {
        if (isPrime[i]) {
            primes[cnt++] = i;
            //cnt++;
        }
    }

    //输出
    for (int i = 0; i < cnt; i++) {
        cout << primes[i] << " ";
        if ((i + 1) % 10 == 0) {
            cout << endl;
        }
    }
    return 0;
}