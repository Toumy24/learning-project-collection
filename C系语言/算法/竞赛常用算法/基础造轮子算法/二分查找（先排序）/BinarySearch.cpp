#include <iostream>
using namespace std;

int binarySearch(int *arr, int l, int r, int key) { //二分查找算法，必须先排序才能使用
    int res = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2; //与(l+r)/2等价，但是防止溢出
        if (arr[mid] == key) {
            res = mid;
            break;
        } else if (arr[mid] < key)
            l = mid + 1;
        else {
            r = mid - 1;
        }
    }
    return res;
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int n = sizeof(arr) / sizeof(arr[0]);
    int key = 15;
    int index = binarySearch(arr, 0, n - 1, key);
    if (index == -1)
        cout << "数组中没有该元素" << endl;
    else cout << "数组中存在该元素，其索引为" << index << endl;
    return 0;
}