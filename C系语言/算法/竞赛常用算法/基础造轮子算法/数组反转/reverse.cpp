#include <iostream>
using namespace std;

//反转数组的算法，核心思路：第一个和最后一个元素互换，第二个和倒数第二个元素互换，以此类推，直到中间结束，因此只需要执行n/2次即可
void reverseArray(int *arr, int n) {
    for (int i = 0; i < n / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[n - i - 1];
        arr[n - i - 1] = temp;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    reverseArray(arr, 5);
    for (int i = 0; i < 5; i++) {
        cout << arr[i] << " ";
    }
    return 0;
}