#include <iostream>
using namespace std;

int len(char *str) {
    int len = 0;
    while (str[len]!= '\0') {
        len++;
    }
    return len;
}

int main(){
    char str[] = "Hello World";
    cout << len(str) << endl;
    return 0;
}