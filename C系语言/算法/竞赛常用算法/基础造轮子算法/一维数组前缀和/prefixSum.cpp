#include <iostream>
using namespace std;

const int N = 10000;

long prefixSum[N + 1];

void prefixSumFunc(int *arr, int n) {
    prefixSum[0] = arr[0];
    for (int i = 1; i < n; i++) {
        prefixSum[i] = prefixSum[i - 1] + arr[i];
    }
    cout << prefixSum[n - 1] << endl;
}

void rangeSum(int l, int r) {
    cout << prefixSum[r] - (l > 0? prefixSum[l - 1] : 0) << endl;
}

int main(){
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    prefixSumFunc(arr, n);
    rangeSum(0, 3);
    return 0;
}