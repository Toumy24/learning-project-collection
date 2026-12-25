#include <iostream>
using namespace std;

//最大值算法
int max(int *arr, int n) {
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[idx]) {
            idx = i; //将idx更新为当前最大值，直到最大
        }
    }
    return arr[idx];
}

//最小值算法
int min(int *arr, int n) {
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[idx]) {
            idx = i; //将idx更新为当前最小值，直到最小
        }
    }
    return arr[idx];
}

int main() {
    int arr[10];
    for (int i = 0; i < 10; i++) {
        cin >> arr[i];
    }
    cout << max(arr, 10) << " " << min(arr, 10) << endl;
    return 0;
}