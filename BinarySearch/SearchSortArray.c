#include "../Mybasic/mybasic.h"

//      LeetCode 33. 搜索旋转排序数组

//      链接: https://leetcode.cn/problems/search-in-rotated-sorted-array/

//      整数数组 nums 按升序排列，数组中的值 互不相同 。
//      在传递给函数之前，nums 在预先未知的某个下标 k（0 <= k < nums.length）上进行了 向左旋转，
//      使数组变为 [nums[k], nums[k+1], ..., nums[n-1], nums[0], nums[1], ..., nums[k-1]]（下标 从 0 开始 计数）。
//      例如， [0,1,2,4,5,6,7] 下标 3 上向左旋转后可能变为 [4,5,6,7,0,1,2] 。
//      给你 旋转后 的数组 nums 和一个整数 target ，如果 nums 中存在这个目标值 target ，则返回它的下标，否则返回 -1 。
//      你必须设计一个时间复杂度为 O(log n) 的算法解决此问题。
//      示例 1：
//          输入：nums = [4,5,6,7,0,1,2], target = 0
//          输出：4
//      示例 2：
//          输入：nums = [4,5,6,7,0,1,2], target = 3
//          输出：-1
//      示例 3：
//          输入：nums = [1], target = 0
//          输出：-1
//      提示：
//          1 <= nums.length <= 5000
//          -104 <= nums[i] <= 104
//          nums 中的每个值都 独一无二
//          题目数据保证 nums 在预先未知的某个下标上进行了旋转
//          -104 <= target <= 104

int SearchSortArray(int *nums, int numsSize, int target);

int CompareInt(const void *a, const void *b);
void ReverseVec(int *vec, int a, int b);

int main()
{
    int n = GenerateRandomNum(1, 20);
    int *vec = GenerateRandomVec(0, 100, n);
    int target = vec[0];
    qsort(vec, n, sizeof(int), CompareInt);
    int index = GenerateRandomNum(0, n - 1);
    ReverseVec(vec, 0, n - 1);
    ReverseVec(vec, 0, index - 1);
    ReverseVec(vec, index, n - 1);
    PrintVecElement(vec, n);
    int ans = SearchSortArray(vec, n, target);
    printf("nums 中的 目标值 %d 的 下标为: %d\n", target, ans);
    FreeVec(vec);
}

int CompareInt(const void *a, const void *b)
{
    int *tema = (int *)a;
    int *temb = (int *)b;
    return (*tema) - (*temb);
}

void ReverseVec(int *vec, int a, int b)
{
    while (a < b)
    {
        int temp = vec[a];
        vec[a] = vec[b];
        vec[b] = temp;
        a++;
        b--;
    }
    return;
}

int SearchSortArray(int *nums, int numsSize, int target)
{
    int left = 0;
    int right = numsSize - 1;
    while (left <= right)
    {
        int mid = left + ((right - left) >> 1);
        if (nums[mid] == target)
        {
            return mid;
        }
        if (nums[left] <= nums[mid])
        {
            if (target >= nums[left] && target < nums[mid])
            {
                right = mid - 1;
            }
            else
            {
                left = mid + 1;
            }
        }
        else
        {
            if (target > nums[mid] && target <= nums[right])
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
    }
    return -1;
}