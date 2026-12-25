#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void swap(int* a, int* b) { //辅助交换函数
    int temp = *a;
    *a = *b;
    *b = temp;
}

//数组较小时使用插入排序，数组较大时使用快速排序
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i]; //取出当前元素（从索引1开始，即数组第二个数）
        int j = i - 1; //初始化指针j=0
        while (j >= 0 && arr[j] > key) { //若arr[j]（数组第一个数）大于key，则把arr[j]后移一位，重置指针，结束循环
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key; //完成插入操作（arr[j-1+1]=当前arr索引位置的元素=key）
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int randIndex = low + rand() % (high - low + 1); //离散均匀分布随机
        swap(&arr[randIndex], &arr[high]); //将随机元素与最后一个元素交换
        int pivot = arr[high]; //选择最后一个元素作为分割点
        int i = low - 1; //初始化左指针（指向分割点前的子数组的最后一个元素）
        for (int j = low; j < high; j++) { //遍历数组从low到high-1
            if (arr[j] < pivot) { //如果元素小于分割点，则将其与左指针后移，并交换arr[i]和arr[j]
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]); //确保分割点在最终有序位置
        quickSort(arr, low, i); //左递归排序分割点左侧子数组
        quickSort(arr, i + 2, high); //右递归排序分割点右侧子数组
    }
}

int main() {
    srand(time(0)); //使用当前时间作为随机数种子
    int arr[] = { 10, 7, 8, 9, 1, 5, 3, 4, 6, 2 };
    int n = sizeof(arr) / sizeof(arr[0]);
    if (n < 10) {
        insertionSort(arr, n);
    } else {
        quickSort(arr, 0, n - 1);
    }
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    return 0;
}
