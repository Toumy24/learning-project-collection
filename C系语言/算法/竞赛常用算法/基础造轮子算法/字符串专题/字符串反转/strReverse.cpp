#include <iostream>
using namespace std;

int len(char *str) {
    int len = 0;
    while (str[len]!= '\0') {
        len++;
    }
    return len;
}

//反转字符数组的算法，需要先获取字符串的长度。
void reverseArray(char *str) {
    int n = len(str);
    for (int i = 0; i < n / 2; i++) {
        int temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

int main() {
    char str[] = "hello";
    reverseArray(str);
    cout << str;
    return 0;
}