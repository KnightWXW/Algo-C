#include "../Mybasic/mybasic.h"

//      LeetCode 215. 数组中的第K个最大元素

//      链接: https://leetcode.cn/problems/kth-largest-element-in-an-array/

//      给定整数数组 nums 和整数 k，请返回数组中第 k 个最大的元素。
//      请注意，你需要找的是数组排序后的第 k 个最大的元素，而不是第 k 个不同的元素。
//      你必须设计并实现时间复杂度为 O(n) 的算法解决此问题。
//      示例 1:
//          输入: [3,2,1,5,6,4], k = 2
//          输出: 5
//      示例 2:
//          输入: [3,2,3,1,2,4,5,5,6], k = 4
//          输出: 4
//      提示：
//          1 <= k <= nums.length <= 105
//          -104 <= nums[i] <= 104

int FindKthLargest_A(int *nums, int numsSize, int k);
int FindKthLargest_B(int *nums, int numsSize, int k);
int FindKthLargest_C(int *nums, int numsSize, int k);
int FindKthLargest_D(int *nums, int numsSize, int k);

int main()
{
    int n = GenerateRandomNum(1, 20);
    int *vecA = GenerateRandomVec(0, 100, n);
    int *vecB = (int *)malloc(n * sizeof(int));
    memcpy(vecB, vecA, n * sizeof(int));
    int *vecC = (int *)malloc(n * sizeof(int));
    memcpy(vecC, vecA, n * sizeof(int));
    int *vecD = (int *)malloc(n * sizeof(int));
    memcpy(vecD, vecA, n * sizeof(int));
    int k = GenerateRandomNum(0, n - 1);
    PrintVecElement(vecA, n);
    int ansA = FindKthLargest_A(vecA, n, k);
    int ansB = FindKthLargest_B(vecB, n, k);
    int ansC = FindKthLargest_C(vecC, n, k);
    int ansD = FindKthLargest_D(vecD, n, k);
    printf("数组中的第%d个最大元素为: %d\n", k, ansA);
    printf("数组中的第%d个最大元素为: %d\n", k, ansB);
    printf("数组中的第%d个最大元素为: %d\n", k, ansC);
    printf("数组中的第%d个最大元素为: %d\n", k, ansD);
    FreeVec(vecA);
    FreeVec(vecB);
    FreeVec(vecC);
    FreeVec(vecD);
}

int CompareInt(const void *a, const void *b)
{
    int *tema = (int *)a;
    int *temb = (int *)b;
    return (*tema) - (*temb);
}

// 内置排序函数
// Time: O(NlogN)
// Space: O(logN)
int FindKthLargest_A(int *nums, int numsSize, int k)
{
    qsort(nums, numsSize, sizeof(int), CompareInt);
    return nums[numsSize - k];
}

void Swap(int *nums, int a, int b)
{
    int tem = nums[a];
    nums[a] = nums[b];
    nums[b] = tem;
}

int Partition(int *nums, int left, int right)
{
    int index = (left + rand() % (right - left + 1));
    Swap(nums, index, left);
    int pivot = nums[left];
    int i = left + 1;
    int j = right;
    while (1)
    {

        while (i <= j && nums[i] < pivot)
        {
            i++;
        }
        while (i <= j && nums[j] > pivot)
        {
            j--;
        }
        if (i >= j)
        {
            break;
        }
        Swap(nums, i, j);
        i++;
        j--;
    }
    Swap(nums, left, j);
    return j;
}

int QuickSort(int *nums, int left, int right, int target)
{
    if (left == right)
    {
        return nums[left];
    }
    int pos = Partition(nums, left, right);
    if (pos == target)
    {
        return nums[pos];
    }
    else if (pos < target)
    {
        return QuickSort(nums, pos + 1, right, target);
    }
    else
    {
        return QuickSort(nums, left, pos - 1, target);
    }
}

// 快速排序
// Time: O(NlogN)
// Space: O(logN)
int FindKthLargest_B(int *nums, int numsSize, int k)
{
    return QuickSort(nums, 0, numsSize - 1, numsSize - k);
}

void Heapify(int *nums, int l, int i)
{
    int index = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < l && nums[left] > nums[index])
    {
        index = left;
    }
    if (right < l && nums[right] > nums[index])
    {
        index = right;
    }
    if (index != i)
    {
        Swap(nums, i, index);
        Heapify(nums, l, index);
    }
}

void BuildHeap(int *nums, int l)
{
    for (int i = l / 2 - 1; i >= 0; i--)
    {
        Heapify(nums, l, i);
    }
}

// 堆排序
// Time: O(NlogK)
// Space: O(K)

int FindKthLargest_C(int *nums, int numsSize, int k)
{
    int heapSize = numsSize;
    BuildHeap(nums, numsSize);
    for (int i = numsSize - 1; i >= numsSize - k + 1; --i)
    {
        Swap(nums, 0, i);
        heapSize--;
        Heapify(nums, heapSize, 0);
    }
    return nums[0];
}

// 桶排序
// Time: O(N)
// Space: O(N)
int FindKthLargest_D(int *nums, int numsSize, int k)
{
    int maxVal = INT_MIN;
    int minVal = INT_MAX;
    for (int i = 0; i < numsSize; i++)
    {
        maxVal = fmax(maxVal, nums[i]);
        minVal = fmin(minVal, nums[i]);
    }
    int *bucket = (int *)malloc(sizeof(int) * (maxVal - minVal + 1));
    memset(bucket, 0, sizeof(int) * (maxVal - minVal + 1));
    for (int i = 0; i < numsSize; i++)
    {
        bucket[nums[i] - minVal]++;
    }
    int tk = k;
    for (int i = maxVal - minVal; i >= 0; i--)
    {
        if (bucket[i] == 0)
        {
            continue;
        }
        if (bucket[i] >= tk)
        {
            free(bucket);
            return minVal + i;
        }
        else
        {
            tk -= bucket[i];
        }
    }
    free(bucket);
    return -1;
}