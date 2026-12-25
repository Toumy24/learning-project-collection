#include <iostream>
using namespace std;

//字符串比较算法，通过比较每一位元素是否相同，以及每一位是否非空，来判断两个字符串是否相同
int Compare(char *a, char *b) {
    int i = 0;
    while (a[i] == b[i] && a[i] && b[i]) {
        i++;
    }
    return a[i] == b[i];
}

int main() {
    char str1[] = "hello";
    char str2[] = "hello";
    if (Compare(str1, str2)) {
        cout << "字符串相同" << endl;
    } else {
        cout << "字符串不同" << endl;
    }
    return 0;
}