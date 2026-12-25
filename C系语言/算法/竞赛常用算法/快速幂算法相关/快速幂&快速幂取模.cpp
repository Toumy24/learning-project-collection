#include <iostream>
using namespace std;

using ll = long long;

ll fastpower(ll m, ll n) { //m^n的快速幂算法
    ll res = 1; //初始化结果为1
    while (n > 0) { //当n不为0时
        if (n & 1) { //如果n的二进制当前位为1（从右向左检查）
            res *= m; //则将m乘到结果上
        }
        m *= m; //将m平方，下一轮循环则平方的平方（倍增原理）
        n >>= 1; //将n的二进制数右移一位，下一轮循环检查更高位
    }
    return res;
}

ll fastpowermod(ll m, ll n, ll mod) { //m^n%mod的快速幂取模算法
    ll res = 1;
    m %= mod; //检查，防止溢出
    while (n > 0) {
        if (n & 1) { //同快速幂算法
            res *= m;
            res %= mod; //取模运算，性质：（(a*b)%c = ((a%c)*(b%c))%c）
        }
        m *= m;
        m %= mod; //取模运算，性质同上
        n >>= 1;
    }
    return res;
}


int main() {
    ll m, n, mod;
    cin >> m >> n;
    cout << fastpower(m, n) << endl;
    return 0;
}